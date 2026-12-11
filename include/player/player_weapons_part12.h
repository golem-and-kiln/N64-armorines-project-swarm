#ifndef PLAYER_WEAPONS_PART12_H
#define PLAYER_WEAPONS_PART12_H

#include "common.h"

/* Callback signature stored in PlayerWepDescEntry::on_enter. */
typedef void (*PlayerWepEnterFn)(void *actor, void *pose_state);

/* Active state descriptor entry referenced by PlayerWepState::cur_desc. */
typedef struct PlayerWepDescEntry {
    s32 anim_id;
    u32 slot_04; /* TODO: identify word at 0x04 */
    PlayerWepEnterFn on_enter;
} PlayerWepDescEntry;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepDescEntry, on_enter) == 0x08U, "PlayerWepDescEntry on_enter mismatch");
#endif

/* Actor instance subset accessed by player_weapons_part12 callbacks. */
typedef struct PlayerWepActor {
    u32 reserved_00;     /* TODO: identify word at 0x00 */
    s32 pos_x_bits;      /* 0x04: X position bit-pattern passed to RenderFx_Get_0034 */
    s32 pos_y_bits;      /* 0x08: Y position bit-pattern passed to RenderFx_Get_0034 */
    s32 pos_z_bits;      /* 0x0C: Z position bit-pattern passed to RenderFx_Get_0034 */
    u32 reserved_10[52]; /* TODO: identify fields 0x10-0xDF */
    u32 status_flags;    /* 0xE0: actor status bitflags */
} PlayerWepActor;

STATIC_ASSERT(offsetof(PlayerWepActor, pos_x_bits) == 0x04U, "PlayerWepActor pos_x_bits mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, pos_y_bits) == 0x08U, "PlayerWepActor pos_y_bits mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, pos_z_bits) == 0x0CU, "PlayerWepActor pos_z_bits mismatch");
STATIC_ASSERT(offsetof(PlayerWepActor, status_flags) == 0xE0U, "PlayerWepActor status_flags mismatch");

/* Per-actor weapon/pose state block passed as the second callback parameter. */
typedef struct PlayerWepState {
    u32 reserved_00[11];              /* TODO: identify fields 0x00-0x2B */
    void *anim_table;                 /* 0x2C: state transition table pointer */
    const PlayerWepDescEntry *cur_desc; /* 0x30: active descriptor entry */
    u32 reserved_34[12];              /* TODO: identify fields 0x34-0x63 */
    f32 progress_64;                  /* 0x64: transition progress cleared on entry */
    u32 reserved_68[38];              /* TODO: identify fields 0x68-0xFF */
    void *on_enter;                   /* 0x100: state enter callback */
} PlayerWepState;

#if UINTPTR_MAX == 0xFFFFFFFFU
STATIC_ASSERT(offsetof(PlayerWepState, anim_table) == 0x2CU, "PlayerWepState anim_table mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, cur_desc) == 0x30U, "PlayerWepState cur_desc mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, progress_64) == 0x64U, "PlayerWepState progress_64 mismatch");
STATIC_ASSERT(offsetof(PlayerWepState, on_enter) == 0x100U, "PlayerWepState on_enter mismatch");
#endif

/* Render-set toggle descriptor passed to PlayerWep_Update_0183 and PlayerWep_Update_0185. */
typedef struct PlayerWepRenderSlot {
    u32 reserved_00;    /* TODO: identify word at 0x00 */
    u16 bit_index;      /* 0x04: render-set bit index */
    u16 reserved_06[2]; /* TODO: identify halfwords at 0x06-0x09 */
    u16 group_index;    /* 0x0A: render-set group index */
} PlayerWepRenderSlot;

STATIC_ASSERT(offsetof(PlayerWepRenderSlot, bit_index) == 0x04U, "PlayerWepRenderSlot bit_index mismatch");
STATIC_ASSERT(offsetof(PlayerWepRenderSlot, group_index) == 0x0AU, "PlayerWepRenderSlot group_index mismatch");

/* Header word view for gSceneRegistry. */
typedef struct PlayerWepSceneHeader {
    u32 mode; /* 0x00: active scene mode */
} PlayerWepSceneHeader;

STATIC_ASSERT(sizeof(PlayerWepSceneHeader) == 0x04U, "PlayerWepSceneHeader size mismatch");

#endif /* PLAYER_WEAPONS_PART12_H */
