/* Frustum plane math, culling tests, N64 audio manager thread/DMA/cache, and audio driver initialization. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/frustum_cull_audio_mgr.h"

static const u8 kAudioRspBootUcode[HUD_AUDIO_RSP_BOOT_SIZE] = {0};

static HudAudioDmaBuffer sAudioDmaBuffers[HUD_AUDIO_DMA_BUFFER_COUNT];
static HudAudioTask *sAudioTasks[HUD_AUDIO_TASK_COUNT];
static HudAudioCacheNode *sAudioCacheHead = NULL;

/* Translate an N64 KSEG0/KSEG1 virtual pointer to its physical RDRAM address. */
static u32 Hud_VirtualToPhysical(void *vaddr) {
    /*
     * In the original ROM, the audio manager calls osVirtualToPhysical, which
     * is named osGetTime(void *vaddr) in swarm_sdk.h.
     */
    return osGetTime(vaddr);
}

/* Compute dot product between a plane normal and a 3D point. */
static f32 Hud_PlaneDotVec3(const Vec4f *plane, const Vec3f *point) {
    return (plane->x * point->x) + (plane->y * point->y) + (plane->z * point->z);
}

/* Build a normalized plane equation from three 3D points. */
static void Hud_BuildPlaneFromPoints(Vec4f *plane, void *origin_raw, void *edge_b_raw, void *edge_c_raw) {
    const Vec3f *origin = origin_raw;
    Vec3f first_edge;
    Vec3f second_edge;

    Math_Calc_0007(&first_edge, edge_b_raw, origin_raw);
    Math_Calc_0007(&second_edge, edge_c_raw, edge_b_raw);
    Math_Calc_0010(plane, &second_edge, &first_edge);
    Math_Update_0011(plane);
    plane->w = Hud_PlaneDotVec3(plane, origin);
}

/* Acquire the audio driver's interrupt-guarded counting mutex. */
static void Hud_AcquireDriverMutex(HudAudioDriverMutex *mutex) {
    u32 saved_int = __osDisableInt();
    s32 lock_count = mutex->lock_count + 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_int);
    if (lock_count != 1) {
        osRecvMesg(mutex, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

/* Release the audio driver's interrupt-guarded counting mutex. */
static void Hud_ReleaseDriverMutex(HudAudioDriverMutex *mutex) {
    u32 saved_int = __osDisableInt();
    s32 lock_count = mutex->lock_count - 1;

    mutex->lock_count = lock_count;
    __osRestoreInt(saved_int);
    if (lock_count != 0) {
        osSendMesg(mutex, NULL, HUD_AUDIO_OS_MESG_BLOCK);
    }
}

void Hud_Update_0001(void *planes_raw, void *apex_raw, void *corner0_raw,
                     void *corner1_raw, void *corner2_raw, void *corner3_raw) {
    Vec4f *planes = planes_raw;
    const Vec3f *apex = apex_raw;

    Hud_BuildPlaneFromPoints(&planes[2], corner0_raw, corner1_raw, corner3_raw);
    Hud_BuildPlaneFromPoints(&planes[0], apex_raw, corner0_raw, corner2_raw);
    Hud_BuildPlaneFromPoints(&planes[1], apex_raw, corner3_raw, corner1_raw);
    Hud_BuildPlaneFromPoints(&planes[4], apex_raw, corner1_raw, corner0_raw);
    Hud_BuildPlaneFromPoints(&planes[3], apex_raw, corner2_raw, corner3_raw);

    planes[5].x = -planes[2].x;
    planes[5].y = -planes[2].y;
    planes[5].z = -planes[2].z;
    planes[5].w = Hud_PlaneDotVec3(&planes[5], apex);
}

void Hud_Update_0002(void *plane_raw, void *point_a_raw, void *point_b_raw, void *point_c_raw) {
    Vec4f *plane = plane_raw;

    Hud_BuildPlaneFromPoints(plane, point_a_raw, point_b_raw, point_c_raw);
}

f32 Hud_Calc_0003(void *plane_raw, void *seg_start_raw, void *seg_end_raw) {
    const Vec4f *plane = plane_raw;
    const Vec3f *seg_start = seg_start_raw;
    const Vec3f *seg_end = seg_end_raw;
    f32 start_dot = Hud_PlaneDotVec3(plane, seg_start);
    f32 end_dot = Hud_PlaneDotVec3(plane, seg_end);

    if (end_dot != start_dot) {
        return (plane->w - start_dot) / (end_dot - start_dot);
    }
    return HUD_FRUSTUM_DEFAULT_T;
}

s32 Hud_Calc_0004(void *planes_raw, void *point_raw) {
    const Vec4f *planes = planes_raw;
    const Vec3f *point = point_raw;
    s32 plane_idx;

    for (plane_idx = 0; plane_idx < HUD_FRUSTUM_PLANE_COUNT; plane_idx++) {
        f32 dist = Hud_PlaneDotVec3(&planes[plane_idx], point);

        if (!(dist <= planes[plane_idx].w)) {
            return 0;
        }
    }
    return 1;
}

s32 Hud_Calc_0005(void *planes_raw, void *bounds_raw) {
    const Vec4f *planes = planes_raw;
    const BBox3f *bounds = bounds_raw;
    s32 plane_idx;

    for (plane_idx = 0; plane_idx < HUD_FRUSTUM_PLANE_COUNT; plane_idx++) {
        f32 nx = planes[plane_idx].x;
        f32 ny = planes[plane_idx].y;
        f32 nz = planes[plane_idx].z;
        f32 best_x = bounds->min.x * nx;
        f32 alt_x = bounds->max.x * nx;
        f32 best_y = bounds->min.y * ny;
        f32 alt_y = bounds->max.y * ny;
        f32 best_z = bounds->min.z * nz;
        f32 alt_z = bounds->max.z * nz;

        if (!(best_x <= alt_x)) {
            best_x = alt_x;
        }
        if (!(best_y <= alt_y)) {
            best_y = alt_y;
        }
        if (!(best_z <= alt_z)) {
            best_z = alt_z;
        }
        if (!((best_x + best_y + best_z) <= planes[plane_idx].w)) {
            return 0;
        }
    }
    return 1;
}

void Hud_Update_0006(void *syn_cfg_raw, s32 thread_pri, void *mgr_cfg_raw) {
    HudAudioSynConfig *syn_cfg = syn_cfg_raw;
    const HudAudioMgrConfig *mgr_cfg = mgr_cfg_raw;
    void *dma_state_raw = gMenuState_0057;
    HudAudioDmaState *dma_state = dma_state_raw;
    void *cmd_table_raw = gMenuState_0062;
    HudAudioCmdBufTable *cmd_table = cmd_table_raw;
    u8 *audio_stack_base = kMenuTable_0046;
    void *audio_stack_top = &audio_stack_base[HUD_AUDIO_THREAD_STACK_SIZE];
    s32 heap_arg;
    s32 actual_rate;
    f32 samples_f;
    s32 samples_i;
    u32 idx;

    dma_state->initialized = 0U;
    syn_cfg->dma_new = Hud_Get_0008;

    /*
     * The ROM calls osAiSetFrequency(mgr_cfg->output_rate), which is named
     * osAiSetNextBuffer(u32 frequency) in swarm_sdk.h.
     */
    actual_rate = osAiSetNextBuffer(mgr_cfg->output_rate);
    syn_cfg->output_rate = actual_rate;

    samples_f = (f32)mgr_cfg->retrace_scale * (f32)actual_rate * HUD_AUDIO_INV_FPS;
    samples_i = (s32)samples_f;
    gMenuState_0066 = samples_i;
    if ((f32)(u32)samples_i < samples_f) {
        gMenuState_0066 = samples_i + 1;
    }
    if ((gMenuState_0066 & 0xF) != 0) {
        gMenuState_0066 = (gMenuState_0066 & ~0xF) + 0x10;
    }
    gMenuState_0067 = (u16)gMenuState_0066;

    AudioSynth_Update_0055(&gMenuState_0064, syn_cfg);

    heap_arg = (s32)(uintptr_t)syn_cfg->heap;
    sAudioDmaBuffers[0].node.next = NULL;
    sAudioDmaBuffers[0].node.prev = NULL;
    for (idx = 0U; idx < (HUD_AUDIO_DMA_BUFFER_COUNT - 1U); idx++) {
        SwarmListNode_InsertAfter(&sAudioDmaBuffers[idx + 1U].node, &sAudioDmaBuffers[idx].node);
        sAudioDmaBuffers[idx].ptr = AudioSynth_Get_0019(0, 0, heap_arg, 1, HUD_AUDIO_DMA_BUFFER_SIZE);
    }
    sAudioDmaBuffers[HUD_AUDIO_DMA_BUFFER_COUNT - 1U].ptr =
        AudioSynth_Get_0019(0, 0, heap_arg, 1, HUD_AUDIO_DMA_BUFFER_SIZE);

    for (idx = 0U; idx < HUD_AUDIO_CMD_BUFFER_COUNT; idx++) {
        cmd_table->buffers[idx] =
            AudioSynth_Get_0019(0, 0, heap_arg, 1, mgr_cfg->max_acmd_count * 8);
    }

    gMenuState_0068 = mgr_cfg->max_acmd_count;
    for (idx = 0U; idx < HUD_AUDIO_TASK_COUNT; idx++) {
        HudAudioTask *task =
            AudioSynth_Get_0019(0, 0, heap_arg, 1, (s32)sizeof(HudAudioTask));

        sAudioTasks[idx] = task;
        task->audio_buf = AudioSynth_Get_0019(0, 0, heap_arg, 1, gMenuState_0066 * 4);
        task->sc_task.msg_queue = &gMenuState_0065;
        task->sc_task.msg = task;
        task->sc_task.list_type = HUD_AUDIO_RSP_TASK_TYPE;
        task->sc_task.ucode_boot = kAudioRspBootUcode;
        task->sc_task.ucode_boot_size = (u32)sizeof(kAudioRspBootUcode);
        task->sc_task.list_flags = 0U;
        task->sc_task.ucode = kMenuTable_0044;
        task->sc_task.ucode_size = HUD_AUDIO_UCODE_SIZE;
        task->sc_task.ucode_data = kMenuTable_0045;
        task->sc_task.ucode_data_size = HUD_AUDIO_UCODE_DATA_SIZE;
        task->sc_task.yield_data_ptr = NULL;
        task->sc_task.yield_data_size = 0U;
        task->sc_task.dram_stack = NULL;
        task->sc_task.dram_stack_size = 0U;
        task->sc_task.output_buff = NULL;
        task->sc_task.output_buff_size = NULL;
    }
    gMenuState_0063 = (u32)(uintptr_t)sAudioTasks[0];

    __osSdkHelper_070(&gMenuState_0065, &gMenuState_0051, HUD_AUDIO_QUEUE_CAP_CTRL);
    __osSdkHelper_070(&gMenuState_0061, &gMenuState_0050, HUD_AUDIO_QUEUE_CAP_CTRL);
    __osSdkHelper_070(&gMenuState_0056, &gMenuState_0070, HUD_AUDIO_QUEUE_CAP_DMA);
    osSetEventMesg(HUD_AUDIO_EVENT_AI, &gMenuState_0061,
                   (HudAudioOpaqueTag *)(uintptr_t)HUD_AUDIO_MSG_AI_EVENT);

    sAudioCacheHead = NULL;
    gMenuState_0060 = 0U;
    gMenuState_0069 = heap_arg;

    AnimPose_Get_0096(kMenuTable_0046, HUD_AUDIO_STACK_FILL_BYTE, HUD_AUDIO_THREAD_STACK_SIZE);
    __osSdkHelper_071(&gMenuState_0052, HUD_AUDIO_THREAD_ID, Hud_Update_0007, 0,
                      audio_stack_top, thread_pri);
    osStartThread(&gMenuState_0052);
    osSendMesg(&gMenuState_0061, (HudAudioOpaqueTag *)(uintptr_t)HUD_AUDIO_MSG_AI_EVENT,
               HUD_AUDIO_OS_MESG_NOBLOCK);
}

void Hud_Update_0007(void) {
    HudAudioSchedClient sched_client;
    void *frame_count_raw = kMenuTable_0003;
    const HudAudioGlobalU32 *frame_count = frame_count_raw;
    void *ai_ticks_raw = kMenuTable_0006;
    HudAudioGlobalS32 *ai_ticks = ai_ticks_raw;
    void *elapsed_us_raw = kMenuTable_0007;
    HudAudioGlobalU32 *elapsed_us = elapsed_us_raw;
    u32 retrace_counter = 0U;
    u64 last_ticks = 0ULL;
    s32 done = 0;

    Menu_Update_0076(&gMenuState_0079, &sched_client, (s32)(uintptr_t)&gMenuState_0061);

    while (done == 0) {
        u64 now_ticks = __osSdkHelper_074();
        u64 delta_ticks = now_ticks - last_ticks;
        void *mesg_raw = NULL;
        u32 mesg_id;
        s32 should_pump = 0;

        elapsed_us->value = (u32)((delta_ticks << HUD_AUDIO_USEC_SHIFT) / HUD_AUDIO_USEC_DIVISOR);
        osRecvMesg(&gMenuState_0061, &mesg_raw, HUD_AUDIO_OS_MESG_BLOCK);
        last_ticks = __osSdkHelper_074();

        mesg_id = (u32)(uintptr_t)mesg_raw;
        switch (mesg_id) {
            case HUD_AUDIO_MSG_PRE_NMI:
                break;
            case HUD_AUDIO_MSG_RETRACE:
                retrace_counter++;
                if (retrace_counter >= HUD_AUDIO_RETRACE_LIMIT) {
                    retrace_counter = 0U;
                    should_pump = 1;
                }
                break;
            case HUD_AUDIO_MSG_AI_EVENT:
                should_pump = 1;
                break;
            default:
                break;
        }

        if (should_pump != 0) {
            HudAudioCacheNode *cache_node;

            ai_ticks->value += 1;
            while (((u32)__osSdkHelper_033() & HUD_AUDIO_AI_FIFO_FULL_BIT) == 0U) {
                Hud_Update_0009(sAudioTasks[frame_count->value % HUD_AUDIO_TASK_COUNT]);
            }

            cache_node = sAudioCacheHead;
            while (cache_node != NULL) {
                if (cache_node->ttl != 0U) {
                    cache_node->ttl--;
                }
                cache_node = cache_node->next;
            }
        }
    }

    AudioSynth_Update_0056(&gMenuState_0064);
}

s32 Hud_Get_0008(s32 state_out_addr) {
    void *dma_state_raw = gMenuState_0057;
    HudAudioDmaState *dma_state = dma_state_raw;
    HudAudioDmaStateOut *state_out = (HudAudioDmaStateOut *)(uintptr_t)(u32)state_out_addr;

    if (dma_state->initialized == 0U) {
        dma_state->first_free = &sAudioDmaBuffers[0];
        dma_state->first_used = NULL;
        dma_state->initialized = 1U;
    }
    state_out->state = dma_state;
    return (s32)(uintptr_t)&Hud_Update_0012;
}

s32 Hud_Update_0009(void *task_raw) {
    HudAudioTask *task = task_raw;
    void *cmd_table_raw = gMenuState_0062;
    HudAudioCmdBufTable *cmd_table = cmd_table_raw;
    void *cmd_idx_raw = kMenuTable_0005;
    HudAudioGlobalS32 *cmd_idx = cmd_idx_raw;
    s32 cmd_len = 0;
    void *reply_mesg = NULL;
    u32 phys_audio_buf;
    void *cmd_start;
    void *cmd_end;
    u32 diff_bytes;

    Hud_Update_0010();
    phys_audio_buf = Hud_VirtualToPhysical(task->audio_buf);
    task->samples = (s16)gMenuState_0067;

    Hud_Update_0138();
    cmd_start = cmd_table->buffers[cmd_idx->value];
    cmd_end = AudioSynth_Update_0086(cmd_start, &cmd_len, (s32)phys_audio_buf, (s32)task->samples);
    Hud_Update_0139();

    if (cmd_len == 0) {
        return 0;
    }

    cmd_start = cmd_table->buffers[cmd_idx->value];
    task->sc_task.data_ptr = cmd_start;
    diff_bytes = (u32)((uintptr_t)cmd_end - (uintptr_t)cmd_start);
    task->sc_task.data_size = diff_bytes & ~7U;

    osWritebackDCacheAll();
    Menu_Update_0086(&gMenuState_0079, &task->sc_task);
    cmd_idx->value ^= 1;

    Hud_Update_0123();
    osRecvMesg(&gMenuState_0065, &reply_mesg, HUD_AUDIO_OS_MESG_BLOCK);
    __osSdkHelper_034(task->audio_buf, (s32)task->samples * 4);
    return 1;
}

void Hud_Update_0010(void) {
    void *frame_count_raw = kMenuTable_0003;
    HudAudioGlobalU32 *frame_count = frame_count_raw;
    void *dma_count_raw = kMenuTable_0004;
    HudAudioGlobalU32 *dma_count = dma_count_raw;
    void *dma_state_raw = gMenuState_0057;
    HudAudioDmaState *dma_state = dma_state_raw;
    void *mesg_raw = NULL;
    u32 recv_idx;
    HudAudioDmaBuffer *cur_buf;

    for (recv_idx = 0U; recv_idx < dma_count->value; recv_idx++) {
        osRecvMesg(&gMenuState_0056, &mesg_raw, HUD_AUDIO_OS_MESG_BLOCK);
    }

    cur_buf = dma_state->first_used;
    while (cur_buf != NULL) {
        void *next_raw = cur_buf->node.next;
        HudAudioDmaBuffer *next_buf = next_raw;

        if ((cur_buf->last_frame + 1U) < frame_count->value) {
            if (dma_state->first_used == cur_buf) {
                dma_state->first_used = next_buf;
            }
            SwarmListNode_Unlink(&cur_buf->node);
            if (dma_state->first_free != NULL) {
                SwarmListNode_InsertAfter(&cur_buf->node, &dma_state->first_free->node);
            } else {
                dma_state->first_free = cur_buf;
                cur_buf->node.next = NULL;
                cur_buf->node.prev = NULL;
            }
        }
        cur_buf = next_buf;
    }

    dma_count->value = 0U;
    frame_count->value += 1U;
}

s32 Hud_Update_0011(s32 src_addr, u16 size) {
    void *cache_allocs_raw = kMenuTable_0008;
    HudAudioGlobalS32 *cache_allocs = cache_allocs_raw;
    const HudAudioOpaqueTag *src_ptr = (const HudAudioOpaqueTag *)(uintptr_t)(u32)src_addr;
    HudAudioCacheNode *cur_node = sAudioCacheHead;
    HudAudioCacheNode *reusable_node = NULL;
    u8 *target_payload = NULL;

    while (cur_node != NULL) {
        if (cur_node->src_addr == src_addr) {
            cur_node->ttl = HUD_AUDIO_CACHE_TTL_INIT;
            if (cur_node->size != size) {
                cur_node->size = size;
                memcpy(cur_node->payload, src_ptr, size);
                osWritebackDCache(cur_node->payload, (s32)size);
            }
            target_payload = cur_node->payload;
            break;
        }
        if (cur_node->ttl == 0U) {
            reusable_node = cur_node;
        }
        cur_node = cur_node->next;
    }

    if (target_payload == NULL) {
        if (reusable_node == NULL) {
            reusable_node = AudioSynth_Get_0019(0, 0, gMenuState_0069, 1,
                                                (s32)sizeof(HudAudioCacheNode));
            reusable_node->next = sAudioCacheHead;
            sAudioCacheHead = reusable_node;
            gMenuState_0060 = (u32)(uintptr_t)reusable_node;
            cache_allocs->value += 1;
        }
        reusable_node->src_addr = src_addr;
        reusable_node->ttl = HUD_AUDIO_CACHE_TTL_INIT;
        reusable_node->size = size;
        memcpy(reusable_node->payload, src_ptr, size);
        target_payload = reusable_node->payload;
    }

    return (s32)Hud_VirtualToPhysical(target_payload);
}

void *Hud_Update_0012(s32 rom_offset, s32 length) {
    void *frame_count_raw = kMenuTable_0003;
    const HudAudioGlobalU32 *frame_count = frame_count_raw;
    void *dma_count_raw = kMenuTable_0004;
    HudAudioGlobalU32 *dma_count = dma_count_raw;
    void *dma_state_raw = gMenuState_0057;
    HudAudioDmaState *dma_state = dma_state_raw;
    u32 rom_addr = (u32)rom_offset + (u32)gMenuState_0049;
    s32 rom_end = (s32)(rom_addr + (u32)length);
    HudAudioDmaBuffer *cur_buf = dma_state->first_used;
    HudAudioDmaBuffer *insert_after = NULL;
    HudAudioDmaBuffer *alloc_buf;
    void *next_free_raw;
    HudAudioDmaBuffer *next_free;
    u32 odd_offset;
    u32 aligned_addr;

    while (cur_buf != NULL) {
        void *next_raw;

        if (rom_addr < cur_buf->start_addr) {
            break;
        }
        insert_after = cur_buf;
        if ((s32)(cur_buf->start_addr + (u32)HUD_AUDIO_DMA_BUFFER_SIZE) >= rom_end) {
            cur_buf->last_frame = frame_count->value;
            return (HudAudioOpaqueTag *)(uintptr_t)Hud_VirtualToPhysical(
                &cur_buf->ptr[rom_addr - cur_buf->start_addr]);
        }
        next_raw = cur_buf->node.next;
        cur_buf = next_raw;
    }

    alloc_buf = dma_state->first_free;
    next_free_raw = alloc_buf->node.next;
    next_free = next_free_raw;
    dma_state->first_free = next_free;
    SwarmListNode_Unlink(&alloc_buf->node);

    if (insert_after != NULL) {
        SwarmListNode_InsertAfter(&alloc_buf->node, &insert_after->node);
    } else if (dma_state->first_used != NULL) {
        HudAudioDmaBuffer *old_head = dma_state->first_used;

        dma_state->first_used = alloc_buf;
        alloc_buf->node.next = &old_head->node;
        alloc_buf->node.prev = NULL;
        old_head->node.prev = &alloc_buf->node;
    } else {
        dma_state->first_used = alloc_buf;
        alloc_buf->node.next = NULL;
        alloc_buf->node.prev = NULL;
    }

    odd_offset = rom_addr & 1U;
    aligned_addr = rom_addr - odd_offset;
    alloc_buf->start_addr = aligned_addr;
    alloc_buf->last_frame = frame_count->value;
    dma_count->value += 1U;

    CoreTable_Update_0020(&gCoreState_0039, (s32)aligned_addr, (u32)HUD_AUDIO_DMA_BUFFER_SIZE,
                          (s32)(uintptr_t)alloc_buf->ptr, (s32)(uintptr_t)&gMenuState_0056, 0, 1);

    return (HudAudioOpaqueTag *)(uintptr_t)(Hud_VirtualToPhysical(alloc_buf->ptr) + odd_offset);
}

void Hud_Update_0013(void *driver_raw) {
    HudAudioDriverInit *driver = driver_raw;
    void *audio_pri_raw = kMenuTable_0035;
    const HudAudioGlobalS32 *audio_pri = audio_pri_raw;
    void *ready_flag_raw = kMenuTable_0009;
    HudAudioGlobalS32 *ready_flag = ready_flag_raw;
    HudAudioSynConfig syn_cfg;
    HudAudioMgrConfig mgr_cfg;
    HudAudioCtlChunk *ctl_chunk;
    HudAudioBankFile *bank_file;
    HudAudioBankSortTable *sort_table;
    s32 voice_idx;
    s32 outer_idx;
    s32 inner_idx;

    CoreTable_Update_0012(&driver->mutex);
    Hud_AcquireDriverMutex(&driver->mutex);

    driver->init_state_d8 = 0;
    AudioSynth_Update_0020((s32)(uintptr_t)driver->audio_heap, gMenuState_0093, gMenuState_0094);

    syn_cfg.max_vvoices = HUD_AUDIO_SYN_MAX_VVOICES;
    syn_cfg.max_pvoices = HUD_AUDIO_SYN_MAX_PVOICES;
    syn_cfg.max_updates = HUD_AUDIO_SYN_MAX_UPDATES;
    syn_cfg.max_fx_busses = 0;
    syn_cfg.dma_new = NULL;
    syn_cfg.heap = driver->audio_heap;
    syn_cfg.output_rate = 0;
    syn_cfg.fx_type = HUD_AUDIO_SYN_FX_TYPE;
    syn_cfg.params = kMenuTable_0010;

    mgr_cfg.output_rate = HUD_AUDIO_OUTPUT_RATE_HZ;
    mgr_cfg.retrace_scale = HUD_AUDIO_RETRACE_SCALE;
    mgr_cfg.max_acmd_count = HUD_AUDIO_MAX_ACMD_COUNT;

    Hud_Update_0006(&syn_cfg, audio_pri->value, &mgr_cfg);

    gMenuState_0049 = HUD_AUDIO_TBL_ROM_OFFSET;
    ctl_chunk = (HudAudioCtlChunk *)(uintptr_t)(u32)SysInit_Update_0030(
        HUD_AUDIO_CTL_ROM_SIZE, HUD_AUDIO_CTL_ROM_OFFSET);
    driver->music_player.ctl_param_08 = ctl_chunk->seq_param;
    bank_file = ctl_chunk->bank_file;
    driver->bank_file_80 = bank_file;
    driver->sound_bank_7c = bank_file->bank0;

    Hud_Update_0014(driver);
    Hud_Update_0099(&driver->music_player, (s32)(uintptr_t)driver);

    sort_table = driver->sound_bank_7c->sort_table;
    for (outer_idx = 0; outer_idx < (s32)sort_table->entry_count; outer_idx++) {
        for (inner_idx = outer_idx + 1; inner_idx < (s32)sort_table->entry_count; inner_idx++) {
            u32 lhs_val = sort_table->entries[outer_idx];
            u32 rhs_val = sort_table->entries[inner_idx];

            if (rhs_val < lhs_val) {
                sort_table->entries[outer_idx] = rhs_val;
                sort_table->entries[inner_idx] = lhs_val;
            }
        }
    }

    driver->sndp_config.max_sounds = HUD_AUDIO_SNDP_MAX_SOUNDS;
    driver->sndp_config.max_events = HUD_AUDIO_SNDP_MAX_EVENTS;
    driver->sndp_config.heap = driver->audio_heap;
    /* AudioSynth_Step_0060 is a 4-byte split prologue that falls directly into AudioSynth_Update_0061. */
    AudioSynth_Update_0061(driver->synth_player, &driver->sndp_config, 0);

    for (voice_idx = HUD_AUDIO_VOICE_SLOT_COUNT - 1; voice_idx >= 0; voice_idx--) {
        driver->voice_ids[voice_idx] = HUD_AUDIO_INVALID_SLOT;
    }

    driver->skipped_channel_index = HUD_AUDIO_INVALID_SLOT;
    driver->current_group_id = HUD_AUDIO_INVALID_SLOT;
    driver->next_handle_id = 0;
    driver->frame_counter = 0;
    driver->active_entry_meta_2d20 = NULL;
    driver->master_pan_2d2c = HUD_AUDIO_CENTER_PAN;
    driver->listener_2d30 = NULL;
    driver->attenuate_flag_2d4c = 0;
    driver->reverb_offset_2d34 = 0;

    AudioMix_Update_0007(driver->mix_pool, (s32)(uintptr_t)driver);
    Hud_Calc_0069(driver->channel_pool, (s32)(uintptr_t)driver);

    driver->sfx_volume_2d38 = (f32)gMenuState_0075[0] * HUD_AUDIO_BYTE_TO_NORM;
    driver->default_user_tag = 0;
    driver->music_vol_2d3c = (f32)gMissionState_0698 * HUD_AUDIO_BYTE_TO_NORM;
    ready_flag->value = 1;
    driver->ambient_enabled_2d48 = 1;
    driver->default_pitch_2d50 = HUD_AUDIO_DEFAULT_PITCH;
    driver->sound_mode_2d44 = (s32)gMissionState_0697;

    Hud_ReleaseDriverMutex(&driver->mutex);
}
