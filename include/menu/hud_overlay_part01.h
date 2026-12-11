#ifndef MENU_HUD_OVERLAY_PART01_H
#define MENU_HUD_OVERLAY_PART01_H

#include "common.h"
#include "types/swarm_structs.h"

#define HUD_FRUSTUM_PLANE_COUNT         6
#define HUD_FRUSTUM_DEFAULT_T           1.0f

#define HUD_AUDIO_DMA_BUFFER_COUNT      60U
#define HUD_AUDIO_DMA_BUFFER_SIZE       0x300
#define HUD_AUDIO_CMD_BUFFER_COUNT      2U
#define HUD_AUDIO_TASK_COUNT            3U
#define HUD_AUDIO_RSP_TASK_TYPE         2U
#define HUD_AUDIO_UCODE_SIZE            0x1000U
#define HUD_AUDIO_UCODE_DATA_SIZE       0x0800U
#define HUD_AUDIO_RSP_BOOT_SIZE         0xD0U
#define HUD_AUDIO_QUEUE_CAP_CTRL        10
#define HUD_AUDIO_QUEUE_CAP_DMA         60
#define HUD_AUDIO_EVENT_AI              6U
#define HUD_AUDIO_MSG_RETRACE           1U
#define HUD_AUDIO_MSG_PRE_NMI           4U
#define HUD_AUDIO_MSG_AI_EVENT          7U
#define HUD_AUDIO_RETRACE_LIMIT         21U
#define HUD_AUDIO_THREAD_ID             8
#define HUD_AUDIO_STACK_FILL_BYTE       8
#define HUD_AUDIO_THREAD_STACK_SIZE     0x2800
#define HUD_AUDIO_OS_MESG_NOBLOCK       0
#define HUD_AUDIO_OS_MESG_BLOCK         1
#define HUD_AUDIO_AI_FIFO_FULL_BIT      0x80000000U
#define HUD_AUDIO_USEC_SHIFT            6U
#define HUD_AUDIO_USEC_DIVISOR          3000ULL
#define HUD_AUDIO_INV_FPS               0.01666666753590107f
#define HUD_AUDIO_CACHE_TTL_INIT        3U
#define HUD_AUDIO_CACHE_PAYLOAD_SIZE    0x80
#define HUD_AUDIO_PHYS_ADDR_MASK        0x1FFFFFFFU

#define HUD_AUDIO_SYN_MAX_VVOICES       0x25
#define HUD_AUDIO_SYN_MAX_PVOICES       0x25
#define HUD_AUDIO_SYN_MAX_UPDATES       0x100
#define HUD_AUDIO_SYN_FX_TYPE           6
#define HUD_AUDIO_OUTPUT_RATE_HZ        0x5622U
#define HUD_AUDIO_RETRACE_SCALE         1U
#define HUD_AUDIO_MAX_ACMD_COUNT        0x800
#define HUD_AUDIO_TBL_ROM_OFFSET        0x190D04
#define HUD_AUDIO_CTL_ROM_SIZE          0x10D04
#define HUD_AUDIO_CTL_ROM_OFFSET        0x180000
#define HUD_AUDIO_SNDP_MAX_SOUNDS       0x11
#define HUD_AUDIO_SNDP_MAX_EVENTS       0xC0
#define HUD_AUDIO_VOICE_SLOT_COUNT      16
#define HUD_AUDIO_INVALID_SLOT          (-1)
#define HUD_AUDIO_CENTER_PAN            0x40U
#define HUD_AUDIO_BYTE_TO_NORM          0.003921568859368563f
#define HUD_AUDIO_DEFAULT_PITCH         1.0f

/* Opaque token pointer type for integer OSMesg values and physical-address return handles. */
typedef struct HudAudioOpaqueTag {
    u8 byte_00;
} HudAudioOpaqueTag;

/* Typed view over a 32-bit unsigned counter stored in a byte-typed global table. */
typedef struct HudAudioGlobalU32 {
    u32 value; /* 0x00: unsigned 32-bit counter or status word */
} HudAudioGlobalU32;

STATIC_ASSERT(sizeof(HudAudioGlobalU32) == 0x04U, "HudAudioGlobalU32 size mismatch");

/* Typed view over a 32-bit signed word stored in a byte-typed global table. */
typedef struct HudAudioGlobalS32 {
    s32 value; /* 0x00: signed 32-bit state or config value */
} HudAudioGlobalS32;

STATIC_ASSERT(sizeof(HudAudioGlobalS32) == 0x04U, "HudAudioGlobalS32 size mismatch");

/* Double-buffered RSP audio command list pointer table stored in gMenuState_0062. */
typedef struct HudAudioCmdBufTable {
    void *buffers[HUD_AUDIO_CMD_BUFFER_COUNT]; /* 0x00: alternating audio command list buffers */
} HudAudioCmdBufTable;

/* Libultra synthesizer configuration block passed to Hud_Update_0006 (ALSynConfig). */
typedef struct HudAudioSynConfig {
    s32 max_vvoices;     /* 0x00: maximum virtual voices */
    s32 max_pvoices;     /* 0x04: maximum physical voices */
    s32 max_updates;     /* 0x08: maximum parameter updates per frame */
    s32 max_fx_busses;   /* 0x0C: auxiliary FX bus count */
    void *dma_new;       /* 0x10: DMA callback factory (Hud_Get_0008) */
    void *heap;          /* 0x14: audio ALHeap pointer */
    s32 output_rate;     /* 0x18: actual AI hardware output frequency */
    s8 fx_type;          /* 0x1C: reverb/FX preset selector */
    u8 reserved_1d[3];   /* TODO: verify alignment bytes 0x1D..0x1F */
    void *params;        /* 0x20: custom FX parameter table */
} HudAudioSynConfig;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioSynConfig) == 0x24U, "HudAudioSynConfig size mismatch");
STATIC_ASSERT(offsetof(HudAudioSynConfig, dma_new) == 0x10U, "HudAudioSynConfig dma_new mismatch");
STATIC_ASSERT(offsetof(HudAudioSynConfig, heap) == 0x14U, "HudAudioSynConfig heap mismatch");
STATIC_ASSERT(offsetof(HudAudioSynConfig, output_rate) == 0x18U, "HudAudioSynConfig output_rate mismatch");
STATIC_ASSERT(offsetof(HudAudioSynConfig, fx_type) == 0x1CU, "HudAudioSynConfig fx_type mismatch");
STATIC_ASSERT(offsetof(HudAudioSynConfig, params) == 0x20U, "HudAudioSynConfig params mismatch");
#endif

/* Audio manager startup parameters passed to Hud_Update_0006. */
typedef struct HudAudioMgrConfig {
    u32 output_rate;    /* 0x00: requested DAC sample rate in Hz */
    u32 retrace_scale;  /* 0x04: retrace frame multiplier for sample buffer sizing */
    s32 max_acmd_count; /* 0x08: maximum audio RSP commands per frame */
} HudAudioMgrConfig;

STATIC_ASSERT(sizeof(HudAudioMgrConfig) == 0x0CU, "HudAudioMgrConfig size mismatch");

/* Intrusive DMA cache buffer entry for streaming audio samples from ROM (AMDMABuffer). */
typedef struct HudAudioDmaBuffer {
    SwarmListNode node; /* 0x00: intrusive doubly-linked list links (next/prev) */
    u32 start_addr;     /* 0x08: 2-byte-aligned ROM start address */
    u32 last_frame;     /* 0x0C: audio frame counter when last referenced */
    u8 *ptr;            /* 0x10: 0x300-byte RAM sample buffer */
} HudAudioDmaBuffer;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioDmaBuffer) == 0x14U, "HudAudioDmaBuffer size mismatch");
STATIC_ASSERT(offsetof(HudAudioDmaBuffer, start_addr) == 0x08U, "HudAudioDmaBuffer start_addr mismatch");
STATIC_ASSERT(offsetof(HudAudioDmaBuffer, last_frame) == 0x0CU, "HudAudioDmaBuffer last_frame mismatch");
STATIC_ASSERT(offsetof(HudAudioDmaBuffer, ptr) == 0x10U, "HudAudioDmaBuffer ptr mismatch");
#endif

/* Audio DMA allocator state holding active and free buffer list heads (AMDMAState). */
typedef struct HudAudioDmaState {
    u8 initialized;               /* 0x00: nonzero once free list has been populated */
    u8 reserved_01[3];            /* TODO: verify alignment bytes 0x01..0x03 */
    HudAudioDmaBuffer *first_used; /* 0x04: head of ROM-address-sorted active DMA buffers */
    HudAudioDmaBuffer *first_free; /* 0x08: head of recyclable free DMA buffers */
} HudAudioDmaState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioDmaState) == 0x0CU, "HudAudioDmaState size mismatch");
STATIC_ASSERT(offsetof(HudAudioDmaState, first_used) == 0x04U, "HudAudioDmaState first_used mismatch");
STATIC_ASSERT(offsetof(HudAudioDmaState, first_free) == 0x08U, "HudAudioDmaState first_free mismatch");
#endif

/* Output slot pointer written by Hud_Get_0008 when returning the DMA state block. */
typedef struct HudAudioDmaStateOut {
    HudAudioDmaState *state; /* 0x00: pointer to singleton HudAudioDmaState */
} HudAudioDmaStateOut;

/* Scheduler task wrapper submitted to the RSP audio scheduler (AudioInfo / OSScTask). */
typedef struct HudAudioScTask {
    void *next;              /* 0x00: scheduler task list link */
    s32 state;               /* 0x04: scheduler state flags */
    s32 flags;               /* 0x08: task option flags */
    void *framebuffer;       /* 0x0C: unused for audio tasks */
    u32 list_type;           /* 0x10: OSTask.t.type (M_AUDTASK = 2) */
    u32 list_flags;          /* 0x14: OSTask.t.flags */
    const void *ucode_boot;  /* 0x18: RSP boot microcode text pointer */
    u32 ucode_boot_size;     /* 0x1C: RSP boot microcode size in bytes */
    void *ucode;             /* 0x20: audio RSP microcode text pointer */
    u32 ucode_size;          /* 0x24: audio RSP microcode text size */
    void *ucode_data;        /* 0x28: audio RSP microcode data pointer */
    u32 ucode_data_size;     /* 0x2C: audio RSP microcode data size */
    void *dram_stack;        /* 0x30: DRAM stack pointer (NULL for audio) */
    u32 dram_stack_size;     /* 0x34: DRAM stack size */
    void *output_buff;       /* 0x38: RDP output buffer pointer (NULL for audio) */
    void *output_buff_size;  /* 0x3C: RDP output buffer end pointer */
    void *data_ptr;          /* 0x40: audio RSP command list start pointer */
    u32 data_size;           /* 0x44: audio RSP command list byte size */
    void *yield_data_ptr;    /* 0x48: yield buffer pointer */
    u32 yield_data_size;     /* 0x4C: yield buffer size */
    void *msg_queue;         /* 0x50: completion reply OSMesgQueue */
    void *msg;               /* 0x54: completion message payload (back-pointer to task) */
    u32 reserved_58[4];      /* TODO: verify trailing OSScTask fields 0x58..0x67 */
} HudAudioScTask;

/* Per-frame audio output buffer and scheduler task bundle (0x70 bytes on 32-bit N64). */
typedef struct HudAudioTask {
    void *audio_buf;        /* 0x00: PCM stereo output buffer */
    s16 samples;            /* 0x04: sample frames synthesized into audio_buf */
    u16 reserved_06;        /* TODO: verify alignment halfword at 0x06 */
    HudAudioScTask sc_task; /* 0x08: embedded OSScTask submitted to scheduler */
} HudAudioTask;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioTask) == 0x70U, "HudAudioTask size mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, samples) == 0x04U, "HudAudioTask samples mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task) == 0x08U, "HudAudioTask sc_task mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task.list_type) == 0x18U, "HudAudioTask list_type mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task.data_ptr) == 0x48U, "HudAudioTask data_ptr mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task.data_size) == 0x4CU, "HudAudioTask data_size mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task.msg_queue) == 0x58U, "HudAudioTask msg_queue mismatch");
STATIC_ASSERT(offsetof(HudAudioTask, sc_task.msg) == 0x5CU, "HudAudioTask msg mismatch");
#endif

/* Scheduler client registration node passed to Menu_Update_0076 (OSScClient). */
typedef struct HudAudioSchedClient {
    void *next;      /* 0x00: next registered scheduler client */
    void *msg_queue; /* 0x04: client notification queue */
} HudAudioSchedClient;

/* Singly-linked small-buffer cache node allocated on the audio heap (0x90 bytes on 32-bit). */
typedef struct HudAudioCacheNode {
    struct HudAudioCacheNode *next;            /* 0x00: next cached buffer node */
    s32 src_addr;                              /* 0x04: source address lookup key */
    u16 ttl;                                   /* 0x08: remaining frames before node can be recycled */
    u16 size;                                  /* 0x0A: cached byte length */
    u32 reserved_0c;                           /* TODO: verify alignment word at 0x0C */
    u8 payload[HUD_AUDIO_CACHE_PAYLOAD_SIZE];  /* 0x10: cached data copy */
} HudAudioCacheNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(HudAudioCacheNode) == 0x90U, "HudAudioCacheNode size mismatch");
STATIC_ASSERT(offsetof(HudAudioCacheNode, src_addr) == 0x04U, "HudAudioCacheNode src_addr mismatch");
STATIC_ASSERT(offsetof(HudAudioCacheNode, ttl) == 0x08U, "HudAudioCacheNode ttl mismatch");
STATIC_ASSERT(offsetof(HudAudioCacheNode, size) == 0x0AU, "HudAudioCacheNode size mismatch");
STATIC_ASSERT(offsetof(HudAudioCacheNode, payload) == 0x10U, "HudAudioCacheNode payload mismatch");
#endif

/* Sound player configuration embedded inside HudAudioDriverInit (ALSndpConfig). */
typedef struct HudAudioSndpConfig {
    s32 max_sounds; /* 0x00: maximum concurrent sounds */
    s32 max_events; /* 0x04: maximum queued sound events */
    void *heap;     /* 0x08: audio ALHeap pointer */
} HudAudioSndpConfig;

/* Sound bank entry table sorted in ascending order during driver startup. */
typedef struct HudAudioBankSortTable {
    u8 reserved_00[0x0E]; /* TODO: verify bank table header bytes 0x00..0x0D */
    s16 entry_count;      /* 0x0E: number of 32-bit entries following header */
    u32 entries[1];       /* 0x10: variable-length unsigned 32-bit entry table */
} HudAudioBankSortTable;

STATIC_ASSERT(offsetof(HudAudioBankSortTable, entry_count) == 0x0EU,
              "HudAudioBankSortTable entry_count mismatch");
STATIC_ASSERT(offsetof(HudAudioBankSortTable, entries) == 0x10U,
              "HudAudioBankSortTable entries mismatch");

/* Loaded ALBank header referencing the entry table sorted in Hud_Update_0013. */
typedef struct HudAudioBank {
    u32 reserved_00[3];               /* TODO: verify bank header words 0x00..0x0B */
    HudAudioBankSortTable *sort_table; /* 0x0C: entry table sorted on driver init */
} HudAudioBank;

/* Loaded ALBankFile container pointing to the primary ALBank. */
typedef struct HudAudioBankFile {
    u32 revision;        /* 0x00: bank file format revision */
    HudAudioBank *bank0; /* 0x04: primary instrument/SFX bank */
} HudAudioBankFile;

/* Mapped control-bank header returned by SysInit_Update_0030. */
typedef struct HudAudioCtlChunk {
    u32 reserved_00;             /* TODO: verify word at 0x00 */
    s32 seq_param;               /* 0x04: metadata stored into driver music block */
    u32 reserved_08;             /* TODO: verify word at 0x08 */
    HudAudioBankFile *bank_file; /* 0x0C: mapped ALBankFile pointer */
} HudAudioCtlChunk;

/* Interrupt-guarded counting mutex embedded at offset 0x110 of HudAudioDriverInit. */
typedef struct HudAudioDriverMutex {
    u32 mesg_queue[7]; /* 0x00: OSMesgQueue and inline message storage */
    s32 lock_count;    /* 0x1C: active contention counter */
} HudAudioDriverMutex;

STATIC_ASSERT(sizeof(HudAudioDriverMutex) == 0x20U, "HudAudioDriverMutex size mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverMutex, lock_count) == 0x1CU,
              "HudAudioDriverMutex lock_count mismatch");

/* Music player state sub-block embedded at offset 0x1E74 of HudAudioDriverInit. */
typedef struct HudAudioMusicBlock {
    u32 reserved_00[2]; /* TODO: verify music block header words 0x00..0x07 */
    s32 ctl_param_08;   /* 0x08 (0x1E7C): control-bank parameter copied on startup */
    u8 reserved_0c[0x38]; /* TODO: verify music block payload 0x0C..0x43 */
} HudAudioMusicBlock;

STATIC_ASSERT(sizeof(HudAudioMusicBlock) == 0x44U, "HudAudioMusicBlock size mismatch");

/* Audio driver state layout initialized by Hud_Update_0013. */
typedef struct HudAudioDriverInit {
    u8 reserved_0000[0x24];                        /* TODO: verify header bytes 0x0000..0x0023 */
    HudAudioSndpConfig sndp_config;                /* 0x0024: sound player setup parameters */
    u8 reserved_0030[0x4C];                        /* TODO: verify bytes 0x0030..0x007B */
    HudAudioBank *sound_bank_7c;                   /* 0x007C: primary ALBank pointer */
    HudAudioBankFile *bank_file_80;                /* 0x0080: mapped ALBankFile pointer */
    u8 synth_player[0x54];                         /* 0x0084: libultra ALSndPlayer state */
    s32 init_state_d8;                             /* 0x00D8: cleared on startup */
    s16 voice_ids[HUD_AUDIO_VOICE_SLOT_COUNT];     /* 0x00DC: active voice ID per channel slot */
    u16 reserved_00fc[3];                          /* TODO: verify halfwords 0x00FC..0x0101 */
    s16 skipped_channel_index;                     /* 0x0102: allocating channel slot (-1 idle) */
    s32 frame_counter;                             /* 0x0104: driver tick counter */
    s32 next_handle_id;                            /* 0x0108: next allocated voice handle */
    s32 next_group_handle_10c;                     /* 0x010C: next playback group handle */
    HudAudioDriverMutex mutex;                     /* 0x0110: interrupt-guarded driver mutex */
    u32 reserved_0130[2];                          /* TODO: verify words 0x0130..0x0137 */
    u8 mix_pool[0x1D3C];                           /* 0x0138: delayed/overflow mixer pool */
    HudAudioMusicBlock music_player;               /* 0x1E74: music sequence player state */
    u8 audio_heap[0x10];                           /* 0x1EB8: libultra ALHeap descriptor */
    u8 channel_pool[0xE58];                        /* 0x1EC8: voice channel pool & bank tables */
    void *active_entry_meta_2d20;                  /* 0x2D20: active SFX entry metadata */
    s16 current_group_id;                          /* 0x2D24: owner group sound ID (-1 idle) */
    u16 reserved_2d26;                             /* TODO: verify halfword at 0x2D26 */
    s32 default_tag_2d28;                          /* 0x2D28: default tag ID */
    u8 master_pan_2d2c;                            /* 0x2D2C: center stereo pan value (0x40) */
    u8 reserved_2d2d[3];                           /* TODO: verify alignment bytes 0x2D2D..0x2D2F */
    void *listener_2d30;                           /* 0x2D30: active 3D listener pointer */
    s32 reverb_offset_2d34;                        /* 0x2D34: global reverb offset */
    f32 sfx_volume_2d38;                           /* 0x2D38: master SFX volume (0.0..1.0) */
    f32 music_vol_2d3c;                            /* 0x2D3C: master music volume (0.0..1.0) */
    s32 default_user_tag;                          /* 0x2D40: default user tag */
    s32 sound_mode_2d44;                           /* 0x2D44: stereo/mono output mode */
    s32 ambient_enabled_2d48;                      /* 0x2D48: nonzero enables ambient triggers */
    s32 attenuate_flag_2d4c;                       /* 0x2D4C: nonzero ducks active SFX */
    f32 default_pitch_2d50;                        /* 0x2D50: default voice pitch multiplier */
} HudAudioDriverInit;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(HudAudioDriverInit, sndp_config) == 0x0024U,
              "HudAudioDriverInit sndp_config mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, sound_bank_7c) == 0x007CU,
              "HudAudioDriverInit sound_bank_7c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, bank_file_80) == 0x0080U,
              "HudAudioDriverInit bank_file_80 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, synth_player) == 0x0084U,
              "HudAudioDriverInit synth_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, init_state_d8) == 0x00D8U,
              "HudAudioDriverInit init_state_d8 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, voice_ids) == 0x00DCU,
              "HudAudioDriverInit voice_ids mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, skipped_channel_index) == 0x0102U,
              "HudAudioDriverInit skipped_channel_index mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, mutex) == 0x0110U,
              "HudAudioDriverInit mutex mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, mix_pool) == 0x0138U,
              "HudAudioDriverInit mix_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, music_player) == 0x1E74U,
              "HudAudioDriverInit music_player mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, music_player.ctl_param_08) == 0x1E7CU,
              "HudAudioDriverInit ctl_param_08 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, audio_heap) == 0x1EB8U,
              "HudAudioDriverInit audio_heap mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, channel_pool) == 0x1EC8U,
              "HudAudioDriverInit channel_pool mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, active_entry_meta_2d20) == 0x2D20U,
              "HudAudioDriverInit active_entry_meta_2d20 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, current_group_id) == 0x2D24U,
              "HudAudioDriverInit current_group_id mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, master_pan_2d2c) == 0x2D2CU,
              "HudAudioDriverInit master_pan_2d2c mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, sfx_volume_2d38) == 0x2D38U,
              "HudAudioDriverInit sfx_volume_2d38 mismatch");
STATIC_ASSERT(offsetof(HudAudioDriverInit, default_pitch_2d50) == 0x2D50U,
              "HudAudioDriverInit default_pitch_2d50 mismatch");
#endif

#endif /* MENU_HUD_OVERLAY_PART01_H */
