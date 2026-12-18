/* Debug hex/decimal text output, RGBA5551 framebuffer fill, and camera/render override state helpers. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/debug_text_fb_fill.h"

static u16 SysInit_PackRgba5551(s32 red, s32 green, s32 blue) {
    u32 packed = (((u32)red << 8) & 0xF800U) |
                 (((u32)green << 3) & 0x07C0U) |
                 (((u32)blue >> 2) & 0x003EU) |
                 1U;
    return (u16)packed;
}

void SysInit_Update_0001(u32 value) {
    s32 byte_index;

    for (byte_index = 0; byte_index < 4; byte_index++) {
        u32 shift = (u32)(3 - byte_index) * 8U;
        SysInit_Update_0003((s32)(value >> shift));
    }
}

void SysInit_Update_0002(s32 value) {
    s32 masked = value & 0xFFFF;
    s32 byte_index;

    for (byte_index = 0; byte_index < 2; byte_index++) {
        SysInit_Update_0003(masked >> ((1 - byte_index) * 8));
    }
}

void SysInit_Update_0003(s32 byte_val) {
    s32 high_nibble = (byte_val >> 4) & 0xF;
    s32 low_nibble = byte_val & 0xF;
    s32 ch;

    ch = (high_nibble < 10) ? (high_nibble + '0') : (high_nibble + ('a' - 10));
    Menu_Get_0087(ch);

    ch = (low_nibble < 10) ? (low_nibble + '0') : (low_nibble + ('a' - 10));
    Menu_Get_0087(ch);
}

void SysInit_Update_0004(s32 value) {
    char digits[16];
    char *cursor = &digits[sizeof(digits) - 1];
    u32 magnitude;

    if (value < 0) {
        Menu_Get_0087('-');
        magnitude = 0U - (u32)value;
    } else {
        magnitude = (u32)value;
    }

    *cursor = '\0';
    do {
        cursor--;
        *cursor = (char)((magnitude % 10U) + (u32)'0');
        magnitude /= 10U;
    } while (magnitude != 0U);

    SysInit_Update_0009(cursor);
}

void SysInit_Get_0005(s32 red, s32 green, s32 blue) {
    gMenuState_0092 = (s16)SysInit_PackRgba5551(red, green, blue);
}

void SysInit_Get_0006(s32 red, s32 green, s32 blue) {
    void *clear_raw = kMenuTable_0039;
    u16 *clear_color = clear_raw;

    *clear_color = SysInit_PackRgba5551(red, green, blue);
}

void SysInit_Get_0007(void) {
    void *core_raw = gCoreState_0155;
    const s32 *framebuffer_addr = core_raw;

    gMenuState_0091 = *framebuffer_addr;
}

void SysInit_Get_0008(void) {
    void *width_raw = kAnimTable_0016;
    const s32 *width_ptr = width_raw;
    void *height_raw = kAnimTable_0017;
    const s32 *height_ptr = height_raw;
    void *clear_raw = kMenuTable_0039;
    const u16 *clear_color = clear_raw;
    SysInitPixelBuffer *framebuffer = (SysInitPixelBuffer *)(uintptr_t)(u32)gMenuState_0091;
    s32 pixel_index;

    for (pixel_index = 0; pixel_index < ((*width_ptr) * (*height_ptr)); pixel_index++) {
        framebuffer->pixels[pixel_index] = *clear_color;
    }
}

void SysInit_Update_0009(void *text) {
    const u8 *cursor = text;

    while (*cursor != 0U) {
        Menu_Get_0087((s32)*cursor);
        cursor++;
    }
}

void SysInit_Update_0010(void) {
    void *boot_raw = gBootState_0048;
    SysInitBootState *boot_state = boot_raw;
    void *world_raw = gWorldState_0097;
    const s32 *world_mode = world_raw;
    void *scene_reg = gSceneRegistry;
    s32 can_activate = (SwarmSubsystem_GetActiveValue() == 0U) ? 1 : 0;

    if (*world_mode != 0xC) {
        can_activate = 0;
    }
    if (gCoreState_0118 == 0U) {
        can_activate = 0;
    }
    if (scene_reg == NULL) {
        can_activate = 0;
    }

    if (can_activate != 0) {
        switch (boot_state->mode) {
            case 0:
                boot_state->mode = 1;
                break;
            case 1:
                boot_state->mode = 2;
                break;
            default:
                boot_state->mode = 0;
                break;
        }

        SysInit_Update_0017();
        boot_state->target_actor_id = gActorState_0077;
        gBootState_0049 = gActorState_0077;

        if (gActorFreezeFlag != 1U) {
            void *slot_raw = gRenderState_0108;
            const SwarmEntitySlot *entity_slot = slot_raw;
            void *entity_raw = SwarmEntitySlot_GetFirstEntity(entity_slot);

            if (entity_raw != NULL) {
                const SysInitActorView *actor = entity_raw;

                if (boot_state->mode == 1 &&
                    (gActorState_0077 != actor->actor_id || ((u32)actor->state_id - 0x13U) < 7U)) {
                    boot_state->mode = 2;
                }
                boot_state->target_actor_id = actor->actor_id;
                gBootState_0049 = actor->actor_id;
            }
        }
    } else {
        boot_state->mode = 0;
    }

    if (boot_state->mode != 0) {
        boot_state->countdown = 0xF0;
        boot_state->active = 1;
    } else {
        boot_state->countdown = 0;
        boot_state->active = 0;
    }
}

void SysInit_Get_0011(void) {
    void *boot_raw = gBootState_0048;
    SysInitBootState *boot_state = boot_raw;

    boot_state->active = 0;
    boot_state->mode = 0;
    boot_state->countdown = 0;
}

s32 SysInit_Get_0012(void) {
    return gBootState_0049;
}

s32 SysInit_Get_0013(void) {
    void *boot_raw = gBootState_0048;
    const SysInitBootState *boot_state = boot_raw;

    return boot_state->active;
}

void SysInit_Step_0014(void) {
    void *boot_raw = gBootState_0048;
    SysInitBootState *boot_state = boot_raw;

    boot_state->active = 0;
}

void SysInit_Update_0015(void) {
    void *boot_raw = gBootState_0048;
    const SysInitBootState *boot_state = boot_raw;
    void *render_raw = gRenderState_0108;
    const SysInitRenderState *render_state = render_raw;
    s32 slot_index;

    for (slot_index = 0; slot_index < render_state->slot_count; slot_index++) {
        SysInitRenderSlot *slots = (SysInitRenderSlot *)(uintptr_t)render_state->slots_addr;
        SysInitRenderSlot *slot = &slots[slot_index];

        slot->block = boot_state->saved_blocks[slot_index];
        if (boot_state->mode == 1) {
            slot->vec = boot_state->saved_vecs[slot_index];
            slot->yaw = boot_state->saved_floats[slot_index];
            slot->resource_ptr = (u32)(uintptr_t)RenderSet_Update_0014(
                gSceneRegistry,
                boot_state->saved_ids[slot_index]
            );
        }
    }
}

void SysInit_Get_0016(void) {
    void *boot_raw = gBootState_0048;
    SysInitBootState *boot_state = boot_raw;

    if (boot_state->countdown != 0) {
        boot_state->countdown--;
        if (boot_state->countdown == 0) {
            boot_state->mode = 0;
        }
    }
}
