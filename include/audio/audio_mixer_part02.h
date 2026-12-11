#ifndef AUDIO_MIXER_PART02_H
#define AUDIO_MIXER_PART02_H

#include "common.h"
#include "types/swarm_structs.h"

#define AUDIO_ITEM_FLAG_UPPER_SHIFT 14U
#define AUDIO_ITEM_FLAG_LOWER_MASK  0x3FFFU

#define AUDIO_WORLD_MODE_ACTIVE     0x0C
#define AUDIO_HUD_MODE_PRIMARY      1
#define AUDIO_HUD_MODE_SECONDARY    2
#define AUDIO_HUD_ICON_ID           0x190
#define AUDIO_HUD_BAR_STEP_UP       8
#define AUDIO_HUD_BAR_STEP_DOWN     4
#define AUDIO_HUD_BAR_X_OFFSET      0x17
#define AUDIO_HUD_BAR_MARGIN        0x46
#define AUDIO_HUD_ALPHA_MAX         255
#define AUDIO_HUD_ALPHA_SCALE       200

#define AUDIO_KSEG0_BASE            0x80000000U
#define AUDIO_SCRIPT_SEG_SHIFT      24U
#define AUDIO_SCRIPT_SEG_MASK       0x0FU
#define AUDIO_SCRIPT_ADDR_MASK      0x00FFFFFFU
#define AUDIO_SCRIPT_REG_MASK       0xFFFCU

#define AUDIO_DEBUG_TEXT_BUF_SIZE   256

/* Packed item/descriptor record accessed by AudioMix_Stub_0016..AudioMix_Get_0028. */
typedef struct AudioMixItemDesc {
    s16 slot_00;        /* TODO: verify s16 field at 0x00 */
    s16 slot_02;        /* TODO: verify s16 field at 0x02 */
    s8 slot_04;         /* TODO: verify s8 field at 0x04 */
    s8 slot_05;         /* TODO: verify s8 field at 0x05 */
    u16 packed_flags;   /* bits 15..14 and bits 13..0 */
    s16 slot_08;        /* TODO: verify s16 field at 0x08 */
    s16 slot_0a;        /* TODO: verify s16 field at 0x0A */
    s16 slot_0c;        /* TODO: verify s16 field at 0x0C */
    s8 slot_0e;         /* TODO: verify s8 field at 0x0E */
    s8 slot_0f;         /* TODO: verify s8 field at 0x0F */
    s16 slot_10;        /* TODO: verify s16 field at 0x10 */
    s16 slot_12;        /* TODO: verify s16 field at 0x12 */
    s16 slot_14;        /* TODO: verify s16 field at 0x14 */
} AudioMixItemDesc;

STATIC_ASSERT(sizeof(AudioMixItemDesc) == 0x16U, "AudioMixItemDesc size mismatch");
STATIC_ASSERT(offsetof(AudioMixItemDesc, slot_02) == 0x02U, "AudioMixItemDesc slot_02 mismatch");
STATIC_ASSERT(offsetof(AudioMixItemDesc, packed_flags) == 0x06U, "AudioMixItemDesc packed_flags mismatch");
STATIC_ASSERT(offsetof(AudioMixItemDesc, slot_0c) == 0x0CU, "AudioMixItemDesc slot_0c mismatch");
STATIC_ASSERT(offsetof(AudioMixItemDesc, slot_14) == 0x14U, "AudioMixItemDesc slot_14 mismatch");

/* HUD status meter channel state (0x48 bytes per channel). */
typedef struct AudioHudChannel {
    u32 reserved_00[2]; /* TODO: verify control header words 0x00..0x07 */
    s32 active_state;
    u32 reserved_0c;    /* TODO: verify word at 0x0C */
    f32 pos_x;
    f32 pos_y;
    u32 reserved_18[8]; /* TODO: verify fields 0x18..0x37 */
    s32 current_value;
    u32 reserved_3c[2]; /* TODO: verify fields 0x3C..0x43 */
    s32 target_value;
} AudioHudChannel;

STATIC_ASSERT(sizeof(AudioHudChannel) == 0x48U, "AudioHudChannel size mismatch");
STATIC_ASSERT(offsetof(AudioHudChannel, active_state) == 0x08U, "AudioHudChannel active_state mismatch");
STATIC_ASSERT(offsetof(AudioHudChannel, pos_x) == 0x10U, "AudioHudChannel pos_x mismatch");
STATIC_ASSERT(offsetof(AudioHudChannel, pos_y) == 0x14U, "AudioHudChannel pos_y mismatch");
STATIC_ASSERT(offsetof(AudioHudChannel, current_value) == 0x38U, "AudioHudChannel current_value mismatch");
STATIC_ASSERT(offsetof(AudioHudChannel, target_value) == 0x44U, "AudioHudChannel target_value mismatch");

typedef struct AudioHudPanel {
    AudioHudChannel primary;
    AudioHudChannel secondary;
} AudioHudPanel;

STATIC_ASSERT(sizeof(AudioHudPanel) == 0x90U, "AudioHudPanel size mismatch");
STATIC_ASSERT(offsetof(AudioHudPanel, secondary) == 0x48U, "AudioHudPanel secondary mismatch");

/* 8-byte display/script command entry processed by AudioMix_Update_0030. */
typedef struct AudioScriptOp {
    u8 opcode;
    u8 sub_opcode;
    u16 target_offset;
    u32 value;
} AudioScriptOp;

STATIC_ASSERT(sizeof(AudioScriptOp) == 0x08U, "AudioScriptOp size mismatch");
STATIC_ASSERT(offsetof(AudioScriptOp, value) == 0x04U, "AudioScriptOp value mismatch");

/* Player transform prefix read for debug XYZ overlay. */
typedef struct AudioPlayerTransform {
    u32 reserved_00;    /* TODO: verify player transform header word */
    Vec3f pos;
} AudioPlayerTransform;

STATIC_ASSERT(offsetof(AudioPlayerTransform, pos) == 0x04U, "AudioPlayerTransform pos mismatch");

#endif /* AUDIO_MIXER_PART02_H */
