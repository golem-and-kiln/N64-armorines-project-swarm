/* Frontend menu trigger helpers and N64 RCP scheduler thread, task dispatch,
 * retrace/RSP/RDP interrupt handlers, and client queue management. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "menu/rcp_scheduler_interrupts.h"

static void FrontendPart05_HaltVideoBlack(void) {
    __osSdkHelper_066(1.0f);
    __osSdkHelper_064(kMenuTable_0042, 0, 0, 0);
    __osSdkHelper_058(1);
    __osSdkHelper_065(FRONTEND_PART05_VI_GAMMA_OFF);
    while (1) {
    }
}

static void FrontendPart05_TriggerWatchdogTrap(void) {
    volatile u8 *null_trap = NULL;

    *null_trap = 0U;
}

static f32 FrontendPart05_ElapsedMs(s32 start_hi, u32 start_lo) {
    u64 now = __osSdkHelper_074();
    u64 start = (((u64)(u32)start_hi) << 32) | (u64)start_lo;
    u64 elapsed_ns = ((now - start) << 6) / 3ULL;

    return (f32)elapsed_ns * FRONTEND_PART05_NS_TO_MS;
}

static RcpSchedulerInterruptsFbDesc *FrontendPart05_FindFramebufferDesc(void *framebuffer_ptr) {
    void *fb_table_raw = gWorldState_0081;
    RcpSchedulerInterruptsFbTable *fb_table = fb_table_raw;
    u32 target_addr = (u32)(uintptr_t)framebuffer_ptr;

    if (target_addr == fb_table->entries[0].framebuffer_addr) {
        return &fb_table->entries[0];
    }
    if (target_addr == fb_table->entries[1].framebuffer_addr) {
        return &fb_table->entries[1];
    }
    if (target_addr == fb_table->entries[2].framebuffer_addr) {
        return &fb_table->entries[2];
    }
    return &fb_table->entries[0];
}

static void FrontendPart05_PopGfxTask(RcpSchedulerInterruptsSched *sched) {
    RcpSchedulerInterruptsSchedTask *next_task = sched->gfx_list_head->next;

    sched->gfx_list_head = next_task;
    if (next_task == NULL) {
        sched->gfx_list_tail = NULL;
    }
}

static RcpSchedulerInterruptsSchedTask *FrontendPart05_CheckTaskReady(RcpSchedulerInterruptsSchedTask *task) {
    void *displayed_fb_raw = gCoreState_0129;
    const SwarmS32Slot *displayed_fb_slot = displayed_fb_raw;
    u32 task_fb_addr;

    if (task == NULL) {
        return NULL;
    }

    task_fb_addr = (u32)(uintptr_t)task->framebuffer;
    if (task_fb_addr == (u32)displayed_fb_slot->value) {
        return NULL;
    }
    if (task_fb_addr == (u32)__osSdkHelper_060()) {
        return NULL;
    }
    if (task_fb_addr == (u32)gCoreState_0127) {
        return NULL;
    }
    return task;
}

static void FrontendPart05_SchedulePendingTasks(RcpSchedulerInterruptsSched *sched) {
    void *next_sp_task = NULL;
    void *next_dp_task = NULL;
    s32 avail_rcp = ((sched->cur_rsp_task == NULL) ? FRONTEND_PART05_RCP_RSP : 0) |
                    ((sched->cur_rdp_task == NULL) ? FRONTEND_PART05_RCP_RDP : 0);

    if (Menu_Dispatch_0074(sched, &next_sp_task, &next_dp_task, avail_rcp) != avail_rcp) {
        Menu_Update_0082(sched, next_sp_task, next_dp_task);
    }
}

void Menu_Stub_0065(void) {
}

s32 Menu_Update_0066(void *context_ptr) {
    RcpSchedulerInterruptsMenuContext *context = context_ptr;
    void *actor_raw = gActorState_0083;
    RcpSchedulerInterruptsActorState *actor_state = actor_raw;

    if ((MissionScript_Get_0031(gActorState_0083) == 0) &&
        (CoreCmd_Calc_0019() != 0) &&
        (CoreCmd_Get_0022() == 0) &&
        (CoreCmd_Get_0036() == FRONTEND_PART05_TRIGGER_CMD_ID)) {
        if (actor_state->sub_state.triggered != 0) {
            return (CoreCmd_Get_0022() != 0) ? 1 : 0;
        }
        if (context->suppress_trigger == 0) {
            actor_state->sub_state.triggered = 1;
            SwarmAi_Get_0085();
            return 0;
        }
    }

    if (gCoreState_0119 == 0) {
        return 0;
    }

    return (CoreCmd_Get_0022() != 0) ? 1 : 0;
}

void Menu_Update_0067(void) {
    ActorFx_Update_0104(&gRenderState_0099);
    ActorSlot_Update_0038(gRenderState_0108);
}

s32 Menu_Stub_0068(void) {
    return 0;
}

void Menu_Get_0069(void *table_ptr) {
    RcpSchedulerInterruptsConfigTable *table = table_ptr;

    table->entries[0].config_word = FRONTEND_PART05_CONFIG_WORD_0;
    table->entries[1].config_word = FRONTEND_PART05_CONFIG_WORD_1;
    table->entries[2].config_word = FRONTEND_PART05_CONFIG_WORD_2;
    table->entries[3].config_word = FRONTEND_PART05_CONFIG_WORD_3;
    table->entries[4].config_word = FRONTEND_PART05_CONFIG_WORD_4;
    table->entries[5].config_word = FRONTEND_PART05_CONFIG_WORD_5;
    table->entries[6].config_word = FRONTEND_PART05_CONFIG_WORD_6;
}

void Menu_Update_0070(void *sched_ptr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    void *halt_flag_raw = kMenuTable_0043;
    const SwarmS32Slot *halt_flag_slot = halt_flag_raw;
    void *prenmi_active_raw = kMenuTable_0031;
    SwarmS32Slot *prenmi_active_slot = prenmi_active_raw;
    void *prenmi_timer_raw = kMenuTable_0032;
    SwarmS32Slot *prenmi_timer_slot = prenmi_timer_raw;
    void *event_msg = NULL;

    if (halt_flag_slot->value != 0) {
        FrontendPart05_HaltVideoBlack();
    }

    while (1) {
        u32 msg_code;

        osRecvMesg(&sched->interrupt_q, &event_msg, FRONTEND_PART05_OS_MESG_BLOCK);
        msg_code = (u32)(uintptr_t)event_msg;

        switch (msg_code) {
            case FRONTEND_PART05_MSG_VIDEO:
                if (prenmi_active_slot->value != 0) {
                    prenmi_timer_slot->value -= 1;
                    if (prenmi_timer_slot->value <= 0) {
                        FrontendPart05_HaltVideoBlack();
                    }
                }
                Menu_Update_0071(sched);
                MissionText_Update_0025();
                break;

            case FRONTEND_PART05_MSG_RSP_DONE:
                Menu_Update_0072(sched);
                break;

            case FRONTEND_PART05_MSG_RDP_DONE:
                Menu_Update_0073(sched);
                break;

            case FRONTEND_PART05_MSG_PRE_NMI: {
                RcpSchedulerInterruptsSchedClient *client;

                Hud_Update_0128();
                Hud_Update_0122(-1);
                AudioMix_Update_0001(SwarmAudio_GetStateBuffer());
                prenmi_active_slot->value = 1;
                prenmi_timer_slot->value = FRONTEND_PART05_PRENMI_SHUTDOWN_FRAMES;
                for (client = sched->client_list; client != NULL; client = client->next) {
                    osSendMesg(client->msg_q, &sched->prenmi_msg, FRONTEND_PART05_OS_MESG_NOBLOCK);
                }
                break;
            }

            case FRONTEND_PART05_MSG_CMD:
                Menu_Update_0084(sched);
                break;

            default:
                break;
        }
    }
}

void Menu_Update_0071(void *sched_ptr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    void *prio_timer_raw = kCoreTable_0019;
    SwarmS32Slot *prio_timer_slot = prio_timer_raw;
    void *prio_val_raw = kCoreTable_0022;
    const SwarmS32Slot *prio_val_slot = prio_val_raw;
    void *displayed_fb_raw = gCoreState_0129;
    SwarmS32Slot *displayed_fb_slot = displayed_fb_raw;
    void *fb_queue_raw = gMenuState_0078;
    RcpSchedulerInterruptsFbQueue *fb_queue = fb_queue_raw;
    void *fb_queue_cap_raw = kCoreTable_0033;
    const SwarmU32Slot *fb_queue_cap_slot = fb_queue_cap_raw;
    void *watchdog_raw = kMenuTable_0030;
    SwarmS32Slot *watchdog_slot = watchdog_raw;
    void *queued_task_msg = NULL;
    RcpSchedulerInterruptsSchedClient *client;

    if (prio_timer_slot->value != 0) {
        prio_timer_slot->value -= 1;
        if (prio_timer_slot->value == 0) {
            __osSdkHelper_077((s32)(uintptr_t)&gCoreState_0040, prio_val_slot->value);
        }
    }

    sched->frame_count += 1;

    while (osRecvMesg(&sched->cmd_q, &queued_task_msg, FRONTEND_PART05_OS_MESG_NOBLOCK) != -1) {
        Menu_Get_0079(sched, queued_task_msg);
    }

    gCoreState_0126 += 1;
    if (gCoreState_0140 != 0) {
        s32 swapped_fb = gCoreState_0127;

        gCoreState_0126 = 0;
        gCoreState_0140 = 0;
        gCoreState_0127 = 0;
        displayed_fb_slot->value = swapped_fb;
    }

    if (gCoreState_0142 != 0) {
        RcpSchedulerInterruptsFbDesc *queued_fb = fb_queue->entries[gCoreState_0110];

        if ((u32)(gCoreState_0126 + 1) >= queued_fb->min_retraces) {
            u32 next_read_idx;

            gCoreState_0127 = (s32)queued_fb->framebuffer_addr;
            __osSdkHelper_067((RcpSchedulerInterruptsFramebuffer *)(uintptr_t)queued_fb->framebuffer_addr);
            gCoreState_0142 -= 1;
            gCoreState_0140 += 1;
            next_read_idx = (u32)gCoreState_0110 + 1U;
            if (next_read_idx >= fb_queue_cap_slot->value) {
                next_read_idx = 0U;
            }
            gCoreState_0110 = (s32)next_read_idx;
        }
    }

    if ((sched->cur_rsp_task == NULL) && (sched->cur_rdp_task == NULL)) {
        RcpSchedulerInterruptsSchedTask *head = sched->gfx_list_head;

        if ((head != NULL) &&
            (head->list.type == FRONTEND_PART05_TASK_GFX) &&
            (head->state == FRONTEND_PART05_SC_STATE_YIELDED_GFX)) {
            head->state = FRONTEND_PART05_SC_STATE_SP;
            sched->cur_rsp_task = head;
            FrontendPart05_PopGfxTask(sched);
            Menu_Update_0072(sched);
        }
    }

    watchdog_slot->value += 1;
    if (watchdog_slot->value == FRONTEND_PART05_WATCHDOG_FRAME_LIMIT) {
        FrontendPart05_TriggerWatchdogTrap();
    }

    if ((sched->do_audio != 0) && (sched->cur_rsp_task != NULL)) {
        Menu_Update_0083(sched);
    } else {
        FrontendPart05_SchedulePendingTasks(sched);
    }

    for (client = sched->client_list; client != NULL; client = client->next) {
        osSendMesg(client->msg_q, &sched->retrace_msg, FRONTEND_PART05_OS_MESG_NOBLOCK);
    }

    CoreCmd_Update_0046();
}

void Menu_Update_0072(void *sched_ptr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedTask *task = sched->cur_rsp_task;
    void *watchdog_raw = kMenuTable_0030;
    SwarmS32Slot *watchdog_slot = watchdog_raw;
    void *rsp_time_raw = kMenuTable_0021;
    RcpSchedulerInterruptsF32Slot *rsp_time_slot = rsp_time_raw;
    void *audio_time_raw = kMenuTable_0020;
    RcpSchedulerInterruptsF32Slot *audio_time_slot = audio_time_raw;

    sched->cur_rsp_task = NULL;

    if (((task->state & FRONTEND_PART05_SC_STATE_YIELD) != 0U) &&
        (__osSdkHelper_056(&task->list) != 0)) {
        task->state |= FRONTEND_PART05_SC_STATE_YIELDED;
        if ((task->flags & FRONTEND_PART05_SC_TYPE_MASK) == FRONTEND_PART05_SC_TYPE_XBUS) {
            task->next = sched->gfx_list_head;
            sched->gfx_list_head = task;
            if (sched->gfx_list_tail == NULL) {
                sched->gfx_list_tail = task;
            }
        }
        if ((task->flags & FRONTEND_PART05_SC_FLAG_SWAPBUFFER) != 0U) {
            gMenuFloat_0084 += FrontendPart05_ElapsedMs(gMenuState_0085, gMenuState_0086);
        }
    } else {
        s32 notify_task_done = 0;

        task->state &= ~FRONTEND_PART05_SC_STATE_SP;
        if (task->list.type == FRONTEND_PART05_TASK_GFX) {
            watchdog_slot->value = 0;
            if ((task->flags & FRONTEND_PART05_SC_FLAG_SWAPBUFFER) != 0U) {
                RcpSchedulerInterruptsFbDesc *fb_desc;
                u32 frame_matched;

                gMenuFloat_0084 += FrontendPart05_ElapsedMs(gMenuState_0085, gMenuState_0086);
                rsp_time_slot->value = gMenuFloat_0084;
                audio_time_slot->value = FrontendPart05_ElapsedMs(gMenuState_0082, gMenuState_0083);

                fb_desc = FrontendPart05_FindFramebufferDesc(task->framebuffer);
                frame_matched = (fb_desc->frame_id == gCoreState_0154) ? 1U : 0U;
                Boot_Update_0021((RcpSchedulerInterruptsMsg *)(uintptr_t)frame_matched);
                notify_task_done = 1;
            }
        } else {
            audio_time_slot->value = FrontendPart05_ElapsedMs(gMenuState_0082, gMenuState_0083);
            notify_task_done = 1;
        }

        if (notify_task_done != 0) {
            if (osSendMesg(task->msg_q, task->msg, FRONTEND_PART05_OS_MESG_NOBLOCK) == -1) {
                FrontendPart05_TriggerWatchdogTrap();
            }
        }
        Menu_Update_0081(task);
    }

    FrontendPart05_SchedulePendingTasks(sched);
}

void Menu_Update_0073(void *sched_ptr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedTask *task = sched->cur_rdp_task;
    void *fb_queue_raw = gMenuState_0078;
    RcpSchedulerInterruptsFbQueue *fb_queue = fb_queue_raw;
    void *fb_queue_cap_raw = kCoreTable_0033;
    const SwarmU32Slot *fb_queue_cap_slot = fb_queue_cap_raw;

    task->state &= ~FRONTEND_PART05_SC_STATE_RDP;

    if (task->list.type == FRONTEND_PART05_TASK_GFX) {
        if ((task->flags & FRONTEND_PART05_SC_FLAG_SWAPBUFFER) != 0U) {
            gAudioFloat_0012 = FrontendPart05_ElapsedMs(gMenuState_0087, gMenuState_0088);
        }

        sched->cur_rdp_task = NULL;

        if ((task->flags & FRONTEND_PART05_SC_FLAG_SWAPBUFFER) != 0U) {
            RcpSchedulerInterruptsFbDesc *fb_desc = FrontendPart05_FindFramebufferDesc(task->framebuffer);
            u32 retrace_age;

            gCoreState_0128 = gCoreState_0122;
            gCoreState_0122 = gCoreState_0111;
            gCoreState_0111 = gCoreState_0133;
            retrace_age = (u32)(gCoreState_0126 + 1);
            gCoreState_0133 = (s32)retrace_age;

            if ((retrace_age >= fb_desc->min_retraces) &&
                (gCoreState_0142 == 0) &&
                (gCoreState_0140 == 0)) {
                gCoreState_0127 = (s32)fb_desc->framebuffer_addr;
                __osSdkHelper_067((RcpSchedulerInterruptsFramebuffer *)(uintptr_t)fb_desc->framebuffer_addr);
                gCoreState_0140 += 1;
            } else {
                u32 next_write_idx;

                gCoreState_0142 += 1;
                fb_queue->entries[gCoreState_0141] = fb_desc;
                next_write_idx = (u32)gCoreState_0141 + 1U;
                if (next_write_idx >= fb_queue_cap_slot->value) {
                    next_write_idx = 0U;
                }
                gCoreState_0141 = (s32)next_write_idx;
            }

            Anim_Stub_0058();
        }
    }

    Menu_Update_0081(task);
    FrontendPart05_SchedulePendingTasks(sched);
}

s32 Menu_Dispatch_0074(void *sched_ptr, void *sp_out_ptr, void *dp_out_ptr, s32 avail_rcp) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedTask **sp_out = sp_out_ptr;
    RcpSchedulerInterruptsSchedTask **dp_out = dp_out_ptr;
    RcpSchedulerInterruptsSchedTask *gfx_task = sched->gfx_list_head;
    s32 initial_avail_rcp = avail_rcp;

    if ((sched->do_audio != 0) && ((avail_rcp & FRONTEND_PART05_RCP_RSP) != 0)) {
        if ((gfx_task != NULL) && ((gfx_task->flags & FRONTEND_PART05_SC_FLAG_PARALLEL) != 0U)) {
            *sp_out = gfx_task;
            avail_rcp &= ~FRONTEND_PART05_RCP_RSP;
        } else {
            RcpSchedulerInterruptsSchedTask *audio_task = sched->audio_list_head;

            *sp_out = audio_task;
            sched->do_audio = 0;
            avail_rcp &= ~FRONTEND_PART05_RCP_RSP;
            sched->audio_list_head = audio_task->next;
            if (sched->audio_list_head == NULL) {
                sched->audio_list_tail = NULL;
            }
        }
    } else if (FrontendPart05_CheckTaskReady(gfx_task) != NULL) {
        switch (gfx_task->flags & FRONTEND_PART05_SC_TYPE_MASK) {
            case FRONTEND_PART05_SC_TYPE_XBUS:
                if ((gfx_task->state & FRONTEND_PART05_SC_STATE_YIELDED) != 0U) {
                    if ((avail_rcp & FRONTEND_PART05_RCP_RSP) != 0) {
                        *sp_out = gfx_task;
                        avail_rcp &= ~FRONTEND_PART05_RCP_RSP;
                        if ((gfx_task->state & FRONTEND_PART05_SC_STATE_RDP) != 0U) {
                            *dp_out = gfx_task;
                            avail_rcp &= ~FRONTEND_PART05_RCP_RDP;
                        }
                        FrontendPart05_PopGfxTask(sched);
                    }
                } else if (avail_rcp == FRONTEND_PART05_RCP_BOTH) {
                    *dp_out = gfx_task;
                    *sp_out = gfx_task;
                    avail_rcp = 0;
                    FrontendPart05_PopGfxTask(sched);
                }
                break;

            case FRONTEND_PART05_SC_TYPE_SP:
            case FRONTEND_PART05_SC_TYPE_DRAM_SP:
            case FRONTEND_PART05_SC_TYPE_DRAM_BOTH:
                if ((gfx_task->state & FRONTEND_PART05_SC_STATE_SP) != 0U) {
                    if ((avail_rcp & FRONTEND_PART05_RCP_RSP) != 0) {
                        *sp_out = gfx_task;
                        avail_rcp &= ~FRONTEND_PART05_RCP_RSP;
                    }
                } else if ((gfx_task->state & FRONTEND_PART05_SC_STATE_RDP) != 0U) {
                    if ((avail_rcp & FRONTEND_PART05_RCP_RDP) != 0) {
                        *dp_out = gfx_task;
                        avail_rcp &= ~FRONTEND_PART05_RCP_RDP;
                        FrontendPart05_PopGfxTask(sched);
                    }
                }
                break;

            default:
                break;
        }
    }

    if (avail_rcp != initial_avail_rcp) {
        avail_rcp = Menu_Dispatch_0074(sched, sp_out, dp_out, avail_rcp);
    }
    return avail_rcp;
}

void Menu_Update_0075(void *sched_ptr, void *stack, s32 priority, s32 unused_mode, u8 retrace_count) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;

    (void)unused_mode;
    sched->retrace_msg.type = FRONTEND_PART05_SC_RETRACE_MSG;
    sched->cur_rsp_task = NULL;
    sched->cur_rdp_task = NULL;
    sched->client_list = NULL;
    sched->frame_count = 0;
    sched->audio_list_head = NULL;
    sched->gfx_list_head = NULL;
    sched->audio_list_tail = NULL;
    sched->gfx_list_tail = NULL;
    sched->do_audio = 0;
    sched->prenmi_msg.type = FRONTEND_PART05_SC_PRE_NMI_MSG;

    __osSdkHelper_070(&sched->interrupt_q, sched->int_buf, FRONTEND_PART05_SCHED_QUEUE_LEN);
    __osSdkHelper_070(&sched->cmd_q, sched->cmd_buf, FRONTEND_PART05_SCHED_QUEUE_LEN);

    osSetEventMesg(FRONTEND_PART05_EVENT_SP, &sched->interrupt_q,
                   (RcpSchedulerInterruptsMsg *)(uintptr_t)FRONTEND_PART05_MSG_RSP_DONE);
    osSetEventMesg(FRONTEND_PART05_EVENT_DP, &sched->interrupt_q,
                   (RcpSchedulerInterruptsMsg *)(uintptr_t)FRONTEND_PART05_MSG_RDP_DONE);
    osSetEventMesg(FRONTEND_PART05_EVENT_PRENMI, &sched->interrupt_q,
                   (RcpSchedulerInterruptsMsg *)(uintptr_t)FRONTEND_PART05_MSG_PRE_NMI);

    __osSdkHelper_063(&sched->interrupt_q, (s32)FRONTEND_PART05_MSG_VIDEO, (s32)retrace_count);
    __osSdkHelper_071(sched->thread_storage, FRONTEND_PART05_SCHED_THREAD_ID, Menu_Update_0070,
                      (s32)(uintptr_t)sched, stack, priority);
    osStartThread(sched->thread_storage);
}

void Menu_Update_0076(void *sched_ptr, void *client_ptr, s32 msg_q_addr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedClient *client = client_ptr;
    s32 saved_mask = __osSdkHelper_103(FRONTEND_PART05_OS_IM_NONE);

    client->msg_q = (SwarmMesgQueueWords *)(uintptr_t)(u32)msg_q_addr;
    client->next = sched->client_list;
    sched->client_list = client;
    __osSdkHelper_103(saved_mask);
}

void Menu_Update_0077(void *sched_ptr, s32 client_addr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedClient *target =
        (RcpSchedulerInterruptsSchedClient *)(uintptr_t)(u32)client_addr;
    RcpSchedulerInterruptsSchedClient *prev = NULL;
    RcpSchedulerInterruptsSchedClient *cur = sched->client_list;
    s32 saved_mask = __osSdkHelper_103(FRONTEND_PART05_OS_IM_NONE);

    while (cur != NULL) {
        if (cur == target) {
            if (prev != NULL) {
                prev->next = cur->next;
            } else {
                sched->client_list = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }

    __osSdkHelper_103(saved_mask);
}

s32 Menu_Stub_0078(s32 sched_addr) {
    return sched_addr + FRONTEND_PART05_SCHED_CMD_Q_OFFSET;
}

void Menu_Get_0079(void *sched_ptr, void *task_ptr) {
    RcpSchedulerInterruptsSched *sched = sched_ptr;
    RcpSchedulerInterruptsSchedTask *task = task_ptr;

    if (task->list.type == FRONTEND_PART05_TASK_AUDIO) {
        if (sched->audio_list_tail == NULL) {
            sched->audio_list_head = task;
        } else {
            sched->audio_list_tail->next = task;
        }
        sched->audio_list_tail = task;
        sched->do_audio = 1;
    } else {
        if (sched->gfx_list_tail == NULL) {
            sched->gfx_list_head = task;
        } else {
            sched->gfx_list_tail->next = task;
        }
        sched->gfx_list_tail = task;
    }

    task->next = NULL;
    task->state = task->flags & FRONTEND_PART05_SC_STATE_ACTIVE_MASK;
}

s32 Menu_Update_0080(s32 task_addr) {
    RcpSchedulerInterruptsSchedTask *task =
        (RcpSchedulerInterruptsSchedTask *)(uintptr_t)(u32)task_addr;

    return (s32)(uintptr_t)FrontendPart05_CheckTaskReady(task);
}
