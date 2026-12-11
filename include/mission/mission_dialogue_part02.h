#ifndef MISSION_MISSION_DIALOGUE_PART02_H
#define MISSION_MISSION_DIALOGUE_PART02_H

#include "common.h"

#define MISSION_DIALOGUE_STATE_SIZE         0x30
#define MISSION_MENU_ALLOC_FLAGS            0x3B
#define MISSION_GROUP_MAX_SLOTS             5
#define MISSION_BRIEFING_SECTION_COUNT      5
#define MISSION_STATUS_COMPLETE             2U
#define MISSION_COOP_MODE_TWO_PLAYER        2U
#define MISSION_TARGET_WIDGET_ID            0x387
#define MISSION_WIDGET_FLAG_DISABLED        0x20U
#define MISSION_SCROLL_WIDGET_FLAG_ACTIVE   0x400U
#define MISSION_SCROLL_TEXT_MAX_PERCENT     100
#define MISSION_SCROLL_TEXT_STEP_PERCENT    10
#define MISSION_SCROLL_RESET_TOP_LINE       (-8)
#define MISSION_SCROLL_BASE_POS_Y           0x6E
#define MISSION_SCROLL_HUD_SOUND_ID         0x99
#define MISSION_MEM_SIZE_4MB                0x400000
#define MISSION_PIXEL_BUDGET_4MB            0x12C00
#define MISSION_PIXEL_BUDGET_8MB            0x2A300
#define MISSION_LOW_RES_MAX_WIDTH           0x141U
#define MISSION_TV_TYPE_PAL                 0
#define MISSION_TV_TYPE_NTSC                1
#define MISSION_TV_TYPE_MPAL                2
#define MISSION_VIDEO_TV_ROWS               3
#define MISSION_VIDEO_MODES_PER_ROW         5
#define MISSION_VI_INDEX_ENTRIES_PER_ROW    8
#define MISSION_VI_DITHER_FILTER_ON         0x40
#define MISSION_VI_DITHER_FILTER_OFF        0x80
#define MISSION_VI_DIVOT_OFF                0x20
#define MISSION_VI_GAMMA_OFF                0x02
#define MISSION_VI_MODE_DELAY_INITIAL       0x14
#define MISSION_VI_MODE_APPLY_THRESHOLD     5
#define MISSION_CHAPTER_DIVISOR             1000
#define MISSION_LABEL_STRIDE_OFFSET         8

/* Single 32-bit signed word slot overlaid on global byte buffers. */
typedef struct MissionWordSlot {
    s32 value; /* 0x00: 32-bit integer value */
} MissionWordSlot;

STATIC_ASSERT(sizeof(MissionWordSlot) == 0x04U,
              "MissionWordSlot size mismatch");

/* Opaque typed view for menu stack pointers encoded as integer handles. */
typedef struct MissionMenuStack {
    u32 header_00; /* 0x00: TODO: identify leading menu stack word */
} MissionMenuStack;

/* Per-TV-standard video mode count table rooted at kMissionTable_0666. */
typedef struct MissionVideoModeCounts {
    s32 count[MISSION_VIDEO_TV_ROWS]; /* 0x00: valid mode counts for NTSC/PAL/MPAL */
} MissionVideoModeCounts;

STATIC_ASSERT(sizeof(MissionVideoModeCounts) == 0x0CU,
              "MissionVideoModeCounts size mismatch");

/* 0x1C-byte resolution and overscan preset entry for a TV standard. */
typedef struct MissionVideoPreset {
    s32 width_00;    /* 0x00: framebuffer width in pixels */
    s32 height_04;   /* 0x04: framebuffer height in pixels */
    s32 offset_x_08; /* 0x08: horizontal VI center offset */
    s32 offset_y_0c; /* 0x0C: vertical VI center offset */
    s32 margin_x_10; /* 0x10: horizontal VI overscan margin */
    s32 margin_y_14; /* 0x14: vertical VI overscan margin */
    s32 word_18;     /* 0x18: TODO: identify trailing preset word at 0x18 */
} MissionVideoPreset;

STATIC_ASSERT(sizeof(MissionVideoPreset) == 0x1CU,
              "MissionVideoPreset size mismatch");

/* Five-preset row for one TV standard inside the 3x5 preset matrix. */
typedef struct MissionVideoPresetRow {
    MissionVideoPreset modes[MISSION_VIDEO_MODES_PER_ROW]; /* 0x00: presets for this TV type */
} MissionVideoPresetRow;

STATIC_ASSERT(sizeof(MissionVideoPresetRow) == 0x8CU,
              "MissionVideoPresetRow size mismatch");

/* 0x14-byte per-resolution VI/render flag bundle rooted at kMissionTable_0671. */
typedef struct MissionVideoFlagRow {
    s32 dither_filter_00; /* 0x00: nonzero enables VI dither filter */
    s32 boot_flag_04;     /* 0x04: TODO: identify flag copied to kBootTable_0012 */
    s32 interlaced_08;    /* 0x08: nonzero selects interlaced VI mode index bit */
    s32 boot_flag_0c;     /* 0x0C: TODO: identify flag copied to kBootTable_0013 */
    s32 boot_flag_10;     /* 0x10: TODO: identify flag copied to kBootTable_0014 */
} MissionVideoFlagRow;

STATIC_ASSERT(sizeof(MissionVideoFlagRow) == 0x14U,
              "MissionVideoFlagRow size mismatch");

/* 4-byte entry in the TV-standard/resolution VI mode index lookup table. */
typedef struct MissionViModeIndexEntry {
    u16 vi_mode_id_00; /* 0x00: index into osViModeTable */
    u16 reserved_02;   /* 0x02: TODO: identify halfword at 0x02 */
} MissionViModeIndexEntry;

STATIC_ASSERT(sizeof(MissionViModeIndexEntry) == 0x04U,
              "MissionViModeIndexEntry size mismatch");

/* Eight-entry lookup row per TV standard rooted at kMissionTable_0676. */
typedef struct MissionViModeIndexRow {
    MissionViModeIndexEntry entries[MISSION_VI_INDEX_ENTRIES_PER_ROW]; /* 0x00: mode entries */
} MissionViModeIndexRow;

STATIC_ASSERT(sizeof(MissionViModeIndexRow) == 0x20U,
              "MissionViModeIndexRow size mismatch");

/* N64 OSViCommonRegs layout inside OSViMode (0x04-0x27). */
typedef struct MissionViCommonRegs {
    u32 ctrl_00;      /* 0x00: VI_CONTROL register value */
    u32 width_04;     /* 0x04: VI_WIDTH register value */
    u32 burst_08;     /* 0x08: VI_BURST register value */
    u32 v_sync_0c;    /* 0x0C: VI_V_SYNC register value */
    u32 h_sync_10;    /* 0x10: VI_H_SYNC register value */
    u32 leap_14;      /* 0x14: VI_LEAP register value */
    u32 h_start_18;   /* 0x18: VI_H_START packed (start << 16) | end */
    u32 x_scale_1c;   /* 0x1C: VI_X_SCALE register value */
    u32 v_current_20; /* 0x20: VI_V_CURRENT register value */
} MissionViCommonRegs;

STATIC_ASSERT(sizeof(MissionViCommonRegs) == 0x24U,
              "MissionViCommonRegs size mismatch");

/* N64 OSViFieldRegs layout inside OSViMode (0x14 bytes per field). */
typedef struct MissionViFieldRegs {
    u32 origin_00;  /* 0x00: VI_ORIGIN field byte offset */
    u32 y_scale_04; /* 0x04: VI_Y_SCALE register value */
    u32 v_start_08; /* 0x08: VI_V_START packed (start << 16) | end */
    u32 v_burst_0c; /* 0x0C: VI_V_BURST register value */
    u32 v_intr_10;  /* 0x10: VI_V_INTR register value */
} MissionViFieldRegs;

STATIC_ASSERT(sizeof(MissionViFieldRegs) == 0x14U,
              "MissionViFieldRegs size mismatch");

/* N64 OSViMode structure (0x50 bytes) stored in gMissionState_0779 / kMenuTable_0042. */
typedef struct MissionViMode {
    u8 mode_type_00;               /* 0x00: VI mode type identifier */
    u8 reserved_01[3];             /* 0x01: alignment bytes before com_regs */
    MissionViCommonRegs com_regs;  /* 0x04: common VI hardware registers */
    MissionViFieldRegs fld_regs[2]; /* 0x28: even/odd field VI hardware registers */
} MissionViMode;

STATIC_ASSERT(sizeof(MissionViMode) == 0x50U,
              "MissionViMode size mismatch");
STATIC_ASSERT(offsetof(MissionViMode, com_regs.width_04) == 0x08U,
              "MissionViMode width mismatch");
STATIC_ASSERT(offsetof(MissionViMode, com_regs.h_start_18) == 0x1CU,
              "MissionViMode h_start mismatch");
STATIC_ASSERT(offsetof(MissionViMode, com_regs.x_scale_1c) == 0x20U,
              "MissionViMode x_scale mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[0].origin_00) == 0x28U,
              "MissionViMode fld_regs[0].origin mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[0].y_scale_04) == 0x2CU,
              "MissionViMode fld_regs[0].y_scale mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[0].v_start_08) == 0x30U,
              "MissionViMode fld_regs[0].v_start mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[1].origin_00) == 0x3CU,
              "MissionViMode fld_regs[1].origin mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[1].y_scale_04) == 0x40U,
              "MissionViMode fld_regs[1].y_scale mismatch");
STATIC_ASSERT(offsetof(MissionViMode, fld_regs[1].v_start_08) == 0x44U,
              "MissionViMode fld_regs[1].v_start mismatch");

/* Viewport node linked list updated when framebuffer dimensions change. */
typedef struct MissionViewportNode {
    u32 word_00;                     /* 0x00: TODO: identify viewport header word at 0x00 */
    struct MissionViewportNode *next_04; /* 0x04: next viewport node in list */
    u8 reserved_08[0x284U];          /* 0x08: TODO: identify viewport fields 0x08-0x28B */
    f32 width_28c;                   /* 0x28C: viewport width in pixels */
    f32 height_290;                  /* 0x290: viewport height in pixels */
    s32 origin_x_294;                /* 0x294: viewport X origin */
    s32 origin_y_298;                /* 0x298: viewport Y origin */
} MissionViewportNode;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionViewportNode, next_04) == 0x04U,
              "MissionViewportNode next_04 mismatch");
STATIC_ASSERT(offsetof(MissionViewportNode, width_28c) == 0x28CU,
              "MissionViewportNode width_28c mismatch");
STATIC_ASSERT(offsetof(MissionViewportNode, height_290) == 0x290U,
              "MissionViewportNode height_290 mismatch");
STATIC_ASSERT(offsetof(MissionViewportNode, origin_x_294) == 0x294U,
              "MissionViewportNode origin_x_294 mismatch");
STATIC_ASSERT(offsetof(MissionViewportNode, origin_y_298) == 0x298U,
              "MissionViewportNode origin_y_298 mismatch");
#endif

/* 0x28-byte menu item entry populated by MissionText_Get_0018 and MissionText_Get_0019. */
typedef struct MissionMenuItem {
    u32 word_00;        /* 0x00: TODO: identify item word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify item word at 0x04 */
    u32 flags_08;       /* 0x08: item state flags */
    u32 word_0c;        /* 0x0C: TODO: identify item word at 0x0C */
    u32 word_10;        /* 0x10: TODO: identify item word at 0x10 */
    void *label_ptr_14; /* 0x14: pointer to localized text label */
    u32 reserved_18[4]; /* 0x18: TODO: identify trailing item fields 0x18-0x27 */
} MissionMenuItem;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionMenuItem) == 0x28U,
              "MissionMenuItem size mismatch");
STATIC_ASSERT(offsetof(MissionMenuItem, label_ptr_14) == 0x14U,
              "MissionMenuItem label_ptr_14 mismatch");
#endif

/* 0x28-byte menu widget table entry scanned by widget ID. */
typedef struct MissionDialogueWidget {
    u32 word_00;        /* 0x00: TODO: identify widget word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify widget word at 0x04 */
    u32 flags_08;       /* 0x08: widget state flags */
    s16 pos_x_0c;       /* 0x0C: horizontal position in pixels */
    s16 pos_y_0e;       /* 0x0E: vertical position in pixels */
    u32 word_10;        /* 0x10: TODO: identify widget word at 0x10 */
    s32 widget_id_14;   /* 0x14: widget identifier compared against 0x387 */
    u32 reserved_18[4]; /* 0x18: TODO: identify trailing widget fields 0x18-0x27 */
} MissionDialogueWidget;

STATIC_ASSERT(sizeof(MissionDialogueWidget) == 0x28U,
              "MissionDialogueWidget size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, flags_08) == 0x08U,
              "MissionDialogueWidget flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueWidget, widget_id_14) == 0x14U,
              "MissionDialogueWidget widget_id_14 mismatch");

/* Scrolling briefing text widget updated by MissionText_Update_0030. */
typedef struct MissionScrollTextWidget {
    u32 word_00;        /* 0x00: TODO: identify widget word at 0x00 */
    u32 word_04;        /* 0x04: TODO: identify widget word at 0x04 */
    u32 flags_08;       /* 0x08: widget display flags */
    s16 pos_x_0c;       /* 0x0C: horizontal position in pixels */
    s16 pos_y_0e;       /* 0x0E: vertical scroll position in pixels */
    u32 word_10;        /* 0x10: TODO: identify widget word at 0x10 */
    void *label_ptr_14; /* 0x14: pointer to current line text */
    u32 word_18;        /* 0x18: TODO: identify widget word at 0x18 */
    s32 alpha_1c;       /* 0x1C: text opacity scaled from scroll_y_10 */
} MissionScrollTextWidget;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionScrollTextWidget, flags_08) == 0x08U,
              "MissionScrollTextWidget flags_08 mismatch");
STATIC_ASSERT(offsetof(MissionScrollTextWidget, pos_y_0e) == 0x0EU,
              "MissionScrollTextWidget pos_y_0e mismatch");
STATIC_ASSERT(offsetof(MissionScrollTextWidget, label_ptr_14) == 0x14U,
              "MissionScrollTextWidget label_ptr_14 mismatch");
STATIC_ASSERT(offsetof(MissionScrollTextWidget, alpha_1c) == 0x1CU,
              "MissionScrollTextWidget alpha_1c mismatch");
#endif

/* Static mission briefing descriptor containing per-section line tables and counts. */
typedef struct MissionBriefingDesc {
    u32 reserved_00[11];                             /* 0x00: TODO: identify header 0x00-0x2B */
    void **line_tables_2c[MISSION_BRIEFING_SECTION_COUNT]; /* 0x2C: line pointer arrays */
    u16 line_counts_40[MISSION_BRIEFING_SECTION_COUNT];    /* 0x40: per-section line counts */
} MissionBriefingDesc;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionBriefingDesc, line_tables_2c) == 0x2CU,
              "MissionBriefingDesc line_tables_2c mismatch");
STATIC_ASSERT(offsetof(MissionBriefingDesc, line_counts_40) == 0x40U,
              "MissionBriefingDesc line_counts_40 mismatch");
#endif

/* Dynamic 0x30-byte mission dialogue/summary screen state. */
typedef struct MissionDialogueState {
    void *alloc_handle_00;         /* 0x00: cache allocation handle released on teardown */
    s32 slot_index_04;             /* 0x04: active mission slot index inside group */
    s32 top_line_08;               /* 0x08: current top visible line index */
    s32 text_percent_0c;           /* 0x0C: text reveal percentage (0..100) */
    f32 scroll_y_10;               /* 0x10: fractional vertical scroll offset */
    s32 secondary_id_14;           /* 0x14: secondary mission/level identifier */
    s32 primary_id_18;             /* 0x18: primary mission/level identifier */
    s32 fx_handle_1c;              /* 0x1C: mission group index from ActorFx_Dispatch_0109 */
    s32 section_index_20;          /* 0x20: active briefing section index */
    u32 mission_passed_24;         /* 0x24: nonzero when mission objectives passed */
    u32 is_review_mode_28;         /* 0x28: nonzero when viewing debriefing in review mode */
    MissionBriefingDesc *desc_2c;  /* 0x2C: static mission briefing descriptor */
} MissionDialogueState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(sizeof(MissionDialogueState) == 0x30U,
              "MissionDialogueState size mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, slot_index_04) == 0x04U,
              "MissionDialogueState slot_index_04 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, top_line_08) == 0x08U,
              "MissionDialogueState top_line_08 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, scroll_y_10) == 0x10U,
              "MissionDialogueState scroll_y_10 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, primary_id_18) == 0x18U,
              "MissionDialogueState primary_id_18 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, mission_passed_24) == 0x24U,
              "MissionDialogueState mission_passed_24 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueState, desc_2c) == 0x2CU,
              "MissionDialogueState desc_2c mismatch");
#endif

/* Allocation handle returned by Boot_Update_0012 whose first word points to state data. */
typedef struct MissionAllocHandle {
    MissionDialogueState *state_00; /* 0x00: pointer to allocated 0x30-byte dialogue state */
} MissionAllocHandle;

/* Player profile sub-struct referenced at offset 0x570 of MissionPlayerEntity. */
typedef struct MissionPlayerProfile {
    u8 reserved_00[0x32U]; /* 0x00: TODO: identify profile fields 0x00-0x31 */
    u8 flag_32;            /* 0x32: cleared on co-op debriefing handoff */
} MissionPlayerProfile;

STATIC_ASSERT(offsetof(MissionPlayerProfile, flag_32) == 0x32U,
              "MissionPlayerProfile flag_32 mismatch");

/* Active player entity fields accessed by mission dialogue transitions. */
typedef struct MissionPlayerEntity {
    u8 reserved_000[0x568U];              /* 0x000: TODO: identify player fields 0x000-0x567 */
    s32 slot_568;                         /* 0x568: TODO: identify state set to 3 on co-op exit */
    s32 profile_id_56c;                   /* 0x56C: player profile/slot identifier */
    MissionPlayerProfile *profile_data_570; /* 0x570: player profile data pointer */
    u8 reserved_574[0x08U];               /* 0x574: TODO: identify player fields 0x574-0x57B */
    s32 objective_ready_57c;              /* 0x57C: nonzero required to pass mission group */
    u8 reserved_580[0x07U];               /* 0x580: TODO: identify player fields 0x580-0x586 */
    u8 sync_rank_587;                     /* 0x587: byte synchronized to max across co-op players */
    u8 reserved_588[0xD0U];               /* 0x588: TODO: identify player fields 0x588-0x657 */
    void *ctrl_ctx_658;                   /* 0x658: per-player controller context pointer */
    u8 reserved_65c[0x144U];              /* 0x65C: TODO: identify player fields 0x65C-0x79F */
    s32 slot_7a0;                         /* 0x7A0: cleared on mission debriefing completion */
    u8 reserved_7a4[0x50U];               /* 0x7A4: TODO: identify player fields 0x7A4-0x7F3 */
    s32 slot_7f4;                         /* 0x7F4: set to 1 on co-op debriefing handoff */
    u8 reserved_7f8[0x518U];              /* 0x7F8: TODO: identify player fields 0x7F8-0xD0F */
    struct MissionPlayerEntity *next_d10; /* 0xD10: next active player entity in linked list */
} MissionPlayerEntity;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionPlayerEntity, slot_568) == 0x568U,
              "MissionPlayerEntity slot_568 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, profile_id_56c) == 0x56CU,
              "MissionPlayerEntity profile_id_56c mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, profile_data_570) == 0x570U,
              "MissionPlayerEntity profile_data_570 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, objective_ready_57c) == 0x57CU,
              "MissionPlayerEntity objective_ready_57c mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, sync_rank_587) == 0x587U,
              "MissionPlayerEntity sync_rank_587 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, ctrl_ctx_658) == 0x658U,
              "MissionPlayerEntity ctrl_ctx_658 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, slot_7a0) == 0x7A0U,
              "MissionPlayerEntity slot_7a0 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, slot_7f4) == 0x7F4U,
              "MissionPlayerEntity slot_7f4 mismatch");
STATIC_ASSERT(offsetof(MissionPlayerEntity, next_d10) == 0xD10U,
              "MissionPlayerEntity next_d10 mismatch");
#endif

/* Active mission dialogue/summary menu screen context. */
typedef struct MissionDialogueScreen {
    u32 reserved_00[3];                /* 0x00: TODO: identify screen header words 0x00-0x0B */
    MissionDialogueWidget *widgets_0c; /* 0x0C: array of screen widgets */
    s32 widget_count_10;               /* 0x10: number of entries in widgets_0c */
    u32 word_14;                       /* 0x14: TODO: identify screen word at 0x14 */
    u32 word_18;                       /* 0x18: TODO: identify screen word at 0x18 */
    MissionPlayerEntity *player_ctx_1c; /* 0x1C: active player context pointer */
    void *ctrl_ctx_20;                 /* 0x20: active controller context pointer */
    MissionDialogueState *state_24;    /* 0x24: attached 0x30-byte dialogue state */
    u32 word_28;                       /* 0x28: TODO: identify screen word at 0x28 */
    f32 elapsed_time_2c;               /* 0x2C: elapsed screen timer in seconds/ticks */
} MissionDialogueScreen;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(MissionDialogueScreen, widgets_0c) == 0x0CU,
              "MissionDialogueScreen widgets_0c mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, widget_count_10) == 0x10U,
              "MissionDialogueScreen widget_count_10 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, player_ctx_1c) == 0x1CU,
              "MissionDialogueScreen player_ctx_1c mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, state_24) == 0x24U,
              "MissionDialogueScreen state_24 mismatch");
STATIC_ASSERT(offsetof(MissionDialogueScreen, elapsed_time_2c) == 0x2CU,
              "MissionDialogueScreen elapsed_time_2c mismatch");
#endif

/* World state block rooted at gWorldState_0099 cleared during debriefing exit. */
typedef struct MissionWorldStateBlock {
    u8 reserved_00[0x74U]; /* 0x00: TODO: identify world state fields 0x00-0x73 */
    s32 flag_74;           /* 0x74: cleared when leaving mission debriefing */
} MissionWorldStateBlock;

STATIC_ASSERT(offsetof(MissionWorldStateBlock, flag_74) == 0x74U,
              "MissionWorldStateBlock flag_74 mismatch");

#endif /* MISSION_MISSION_DIALOGUE_PART02_H */
