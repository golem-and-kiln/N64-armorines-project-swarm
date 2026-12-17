/* Material RDP state setup, texture binding, color/fog combiner selection, and geometry mode emission. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "boot/material_rdp_combiner.h"

#define BOOT_MAT_FLAG_ALT_BLEND        0x00000002U
#define BOOT_MAT_FLAG_NO_CULL_BACK     0x00000004U
#define BOOT_MAT_FLAG_USE_TEX_DIMS     0x00000010U
#define BOOT_MAT_FLAG_GEOM_SHADE_ALT   0x00000040U
#define BOOT_MAT_FLAG_GEOM_PRESET_6    0x00000080U
#define BOOT_MAT_FLAG_ALPHA_CULL       0x00000100U
#define BOOT_MAT_FLAG_GEOM_ALT         0x00000200U
#define BOOT_MAT_FLAG_PRIM_ENV_MODE    0x00000400U
#define BOOT_MAT_FLAG_ENV_ALPHA_MODE   0x00001000U
#define BOOT_MAT_FLAG_OTHERMODE_TFILT  0x00002000U
#define BOOT_MAT_FLAG_CLAMP_S          0x00008000U
#define BOOT_MAT_FLAG_CLAMP_T          0x00010000U
#define BOOT_MAT_FLAG_MIRROR_S         0x00020000U
#define BOOT_MAT_FLAG_MIRROR_T         0x00040000U

#define BOOT_RDP_CMD_D7_DISABLE_TEX    0xD7000000U
#define BOOT_RDP_CMD_GEOM_BASE         0xD9000000U
#define BOOT_RDP_CMD_GEOM_ALL_MASK     0xD9FFFFFFU
#define BOOT_RDP_CMD_SETOTHERMODE_H_TF 0xE3000F00U
#define BOOT_RDP_OTHERMODE_H_TF_VAL    0x00010000U
#define BOOT_RDP_CMD_PIPESYNC          0xE7000000U
#define BOOT_RDP_CMD_SETPRIMCOLOR      0xFA000000U
#define BOOT_RDP_CMD_SETENVCOLOR       0xFB000000U

#define BOOT_GEOM_CLEAR_BASE           0x00260404U
#define BOOT_GEOM_SET_BASE             0x00200004U
#define BOOT_GEOM_SET_LIGHTING         0x00020000U
#define BOOT_GEOM_SET_CULL_BACK        0x00000400U
#define BOOT_GEOM_SET_TEX_LIGHTS       0x00060000U

#define BOOT_TEX_FMT_CI4               4U
#define BOOT_TEX_FMT_CI8               5U

#define BOOT_FOG_MODE_MAX              7U
#define BOOT_FOG_MODE_PRIM_ALPHA_6     6U

static void Boot_EmitRdpCmd(u32 w0, u32 w1) {
    BootRdpCommand *cmd = (BootRdpCommand *)(uintptr_t)gBootState_0044;

    cmd->w0 = w0;
    cmd->w1 = w1;
    gBootState_0044 = (u32)(uintptr_t)(cmd + 1);
}

static u32 Boot_PackRgba(u8 r, u8 g, u8 b, u8 a) {
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

static u32 Boot_PackFloatRgba(f32 r, f32 g, f32 b, f32 a) {
    u8 rb = (u8)((u32)r & 0xFFU);
    u8 gb = (u8)((u32)g & 0xFFU);
    u8 bb = (u8)((u32)b & 0xFFU);
    u8 ab = (u8)((u32)a & 0xFFU);

    return Boot_PackRgba(rb, gb, bb, ab);
}

static void Boot_ApplyFogCombiner(const BootMaterialDesc *mat,
                                  const BootFogState *fog,
                                  const BootFloatPair *fog_gb,
                                  const BootFloatPair *color_pair,
                                  s32 zero_fog_preset,
                                  const s32 fog_presets[BOOT_FOG_MODE_MAX]) {
    u32 fog_mode = fog->mode;
    u32 env_rgba;

    if (fog_mode == 0U) {
        Boot_Get_0062(zero_fog_preset);
        return;
    }

    env_rgba = Boot_PackFloatRgba(fog->red, fog_gb->first, fog_gb->second, color_pair->first);
    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETENVCOLOR, env_rgba);

    if (fog_mode <= BOOT_FOG_MODE_MAX) {
        if (fog_mode == BOOT_FOG_MODE_PRIM_ALPHA_6) {
            u8 prim_alpha = (u8)((u32)color_pair->second & 0xFFU);
            u32 prim_rgba = Boot_PackRgba(mat->prim_r, mat->prim_g, mat->prim_b, prim_alpha);

            Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, prim_rgba);
        }
        Boot_Get_0062(fog_presets[fog_mode - 1U]);
    }
}

static void Boot_SelectTexturedCombiner(const BootMaterialDesc *mat,
                                        const BootTexHeader *tex_hdr,
                                        const BootFogState *fog,
                                        const BootFloatPair *fog_gb,
                                        const BootFloatPair *color_pair) {
    static const s32 alt_fog_presets[BOOT_FOG_MODE_MAX] = { 7, 7, 8, 10, 10, 11, 9 };
    static const s32 std_fog_presets[BOOT_FOG_MODE_MAX] = { 14, 14, 15, 16, 16, 17, 9 };
    u32 flags = mat->flags;
    u32 env_rgba;

    if ((flags & BOOT_MAT_FLAG_PRIM_ENV_MODE) != 0U) {
        f32 env_alpha_f = (fog->mode == 0U) ? (f32)mat->prim_a : color_pair->first;
        u8 env_alpha = (u8)((u32)env_alpha_f & 0xFFU);
        s32 preset;

        env_rgba = Boot_PackRgba(mat->env_r, mat->env_g, mat->env_b, env_alpha);
        Boot_EmitRdpCmd(BOOT_RDP_CMD_SETENVCOLOR, env_rgba);

        if ((flags & BOOT_MAT_FLAG_ALT_BLEND) != 0U) {
            if ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) == 0U) {
                preset = 2;
            } else {
                preset = (fog->mode == 0U) ? 0 : 1;
            }
        } else {
            preset = ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) != 0U) ? 3 : 4;
        }
        Boot_Get_0062(preset);
        return;
    }

    if ((flags & BOOT_MAT_FLAG_ALT_BLEND) != 0U) {
        if ((flags & BOOT_MAT_FLAG_OTHERMODE_TFILT) != 0U) {
            if (tex_hdr->format == BOOT_TEX_FMT_CI4 || tex_hdr->format == BOOT_TEX_FMT_CI8) {
                env_rgba = Boot_PackRgba(mat->env_r, mat->env_g, mat->env_b, mat->env_a);
                Boot_EmitRdpCmd(BOOT_RDP_CMD_SETENVCOLOR, env_rgba);
                Boot_Get_0062(0x23);
            } else {
                Boot_Get_0062(5);
            }
        } else {
            Boot_ApplyFogCombiner(mat, fog, fog_gb, color_pair, 6, alt_fog_presets);
        }
        return;
    }

    if ((flags & BOOT_MAT_FLAG_OTHERMODE_TFILT) != 0U) {
        if (tex_hdr->format == BOOT_TEX_FMT_CI4) {
            env_rgba = Boot_PackRgba(mat->env_r, mat->env_g, mat->env_b, mat->env_a);
            Boot_EmitRdpCmd(BOOT_RDP_CMD_SETENVCOLOR, env_rgba);
            Boot_Get_0062(0x25);
        } else if (tex_hdr->format == BOOT_TEX_FMT_CI8) {
            env_rgba = Boot_PackRgba(mat->env_r, mat->env_g, mat->env_b, mat->env_a);
            Boot_EmitRdpCmd(BOOT_RDP_CMD_SETENVCOLOR, env_rgba);
            Boot_Get_0062(0x24);
        } else {
            Boot_Get_0062(0x0C);
        }
    } else {
        Boot_ApplyFogCombiner(mat, fog, fog_gb, color_pair, 0x0D, std_fog_presets);
    }
}

static void Boot_EmitUntexturedState(const BootMaterialDesc *mat,
                                     const BootFogState *fog,
                                     const BootFloatPair *fog_gb,
                                     const BootFloatPair *color_pair) {
    static const s32 untex_fog_presets[BOOT_FOG_MODE_MAX] = { 20, 20, 21, 23, 23, 17, 22 };
    u8 prim_r;
    u8 prim_g;
    u8 prim_b;
    u8 prim_a;

    Boot_EmitRdpCmd(BOOT_RDP_CMD_PIPESYNC, 0U);

    if (kBootTable_0021[0] != 0U) {
        prim_r = kBootTable_0022[0];
        prim_g = kBootTable_0023[0];
        prim_b = kBootTable_0024[0];
    } else {
        prim_r = mat->prim_r;
        prim_g = mat->prim_g;
        prim_b = mat->prim_b;
    }
    prim_a = (kBootTable_0025[0] != 0U) ? kBootTable_0026[0] : mat->prim_a;

    Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR, Boot_PackRgba(prim_r, prim_g, prim_b, prim_a));
    Boot_EmitRdpCmd(BOOT_RDP_CMD_D7_DISABLE_TEX, 0U);

    if ((mat->flags & BOOT_MAT_FLAG_ALT_BLEND) != 0U) {
        Boot_Get_0062(0x12);
    } else {
        Boot_ApplyFogCombiner(mat, fog, fog_gb, color_pair, 0x13, untex_fog_presets);
    }
}

static void Boot_UpdateGeometryMode(const BootMaterialDesc *mat, const BootFogState *fog) {
    void *table13_raw = kBootTable_0013;
    const BootWordSlot *table13 = table13_raw;
    void *table14_raw = kBootTable_0014;
    const BootWordSlot *table14 = table14_raw;
    void *table15_raw = kBootTable_0015;
    const BootWordSlot *table15 = table15_raw;
    u32 flags = mat->flags;
    u32 fog_mode = fog->mode;
    s32 geom_preset = -1;
    u32 clear_mask;
    u32 set_mask;

    if ((flags & BOOT_MAT_FLAG_ALPHA_CULL) != 0U || fog_mode == 1U || fog_mode == 4U || fog_mode == 6U) {
        if (fog_mode == 0U) {
            if ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) != 0U) {
                geom_preset = 3;
            } else if ((flags & BOOT_MAT_FLAG_GEOM_ALT) != 0U) {
                geom_preset = 4;
            } else {
                geom_preset = 1;
            }
        } else {
            geom_preset = ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) != 0U) ? 3 : 5;
        }
    } else if ((flags & BOOT_MAT_FLAG_GEOM_PRESET_6) != 0U) {
        Boot_Get_0063(6);
    } else if ((flags & BOOT_MAT_FLAG_GEOM_ALT) != 0U) {
        geom_preset = 7;
    } else if (table13->value != 0U) {
        geom_preset = (table14->value != 0U) ? 8 : 9;
    } else {
        geom_preset = (table14->value != 0U) ? 10 : 11;
    }

    if (geom_preset != -1) {
        Boot_Get_0063(geom_preset);
    }

    clear_mask = BOOT_GEOM_CLEAR_BASE;
    if ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) != 0U) {
        clear_mask |= table15->value;
    }
    Boot_EmitRdpCmd(BOOT_RDP_CMD_GEOM_BASE | (~clear_mask & 0x00FFFFFFU), 0U);

    set_mask = ((flags & BOOT_MAT_FLAG_ENV_ALPHA_MODE) == 0U) ? table15->value : 0U;
    if (fog_mode == BOOT_FOG_MODE_MAX) {
        set_mask |= BOOT_GEOM_SET_LIGHTING;
    }
    if ((flags & (BOOT_MAT_FLAG_GEOM_SHADE_ALT | BOOT_MAT_FLAG_ALT_BLEND)) == 0U) {
        set_mask |= BOOT_GEOM_SET_LIGHTING;
    }
    set_mask |= BOOT_GEOM_SET_BASE;
    if ((flags & BOOT_MAT_FLAG_NO_CULL_BACK) == 0U) {
        set_mask |= BOOT_GEOM_SET_CULL_BACK;
    }
    if ((flags & BOOT_MAT_FLAG_USE_TEX_DIMS) != 0U) {
        set_mask |= BOOT_GEOM_SET_TEX_LIGHTS;
    }
    Boot_EmitRdpCmd(BOOT_RDP_CMD_GEOM_ALL_MASK, set_mask);
}

s32 Boot_Dispatch_0065(void *p1, s8 p2, u16 p3) {
    BootMaterialDesc *mat = p1;
    void *fog_raw = kBootTable_0018;
    const BootFogState *fog = fog_raw;
    void *fog_gb_raw = gBootFloat_0019;
    const BootFloatPair *fog_gb = fog_gb_raw;
    void *color_pair_raw = kBootTable_0020;
    const BootFloatPair *color_pair = color_pair_raw;
    s32 frame_index = p2;

    (void)p3;

    if ((mat->flags & BOOT_MAT_FLAG_ALPHA_CULL) != 0U && mat->prim_a == 0U) {
        return 0;
    }

    if (mat->tex_id_hi != 0U) {
        void *tex_handle = Boot_Update_0059(&mat->tex_id_hi);
        BootTexInfo tex_info;
        void *timer_raw = kBootTable_0028;
        const BootWordSlot *boot_timer = timer_raw;
        s32 rem0;
        s32 rem1;
        s32 tex_w;
        s32 tex_h;
        s32 s_mode;
        s32 t_mode;

        if (tex_handle == NULL) {
            return 0;
        }

        Boot_Update_0060(tex_handle, &tex_info);

        if (frame_index < 0) {
            frame_index = (s32)(boot_timer->value / (u32)tex_info.header->frame_div);
        }

        rem0 = frame_index % tex_info.divisor0;
        rem1 = (tex_info.divisor1 != 0) ? (frame_index % tex_info.divisor1) : 0;

        if ((mat->flags & BOOT_MAT_FLAG_USE_TEX_DIMS) != 0U) {
            tex_w = 1 << (tex_info.header->width_log2 + 6);
            tex_h = 1 << (tex_info.header->height_log2 + 6);
        } else {
            tex_w = (s32)mat->tex_s_size;
            tex_h = (s32)mat->tex_t_size;
        }

        s_mode = ((mat->flags & (BOOT_MAT_FLAG_CLAMP_S | BOOT_MAT_FLAG_MIRROR_S)) == 0U) ? 2 : 0;
        t_mode = ((mat->flags & (BOOT_MAT_FLAG_CLAMP_T | BOOT_MAT_FLAG_MIRROR_T)) == 0U) ? 2 : 0;
        if ((mat->flags & BOOT_MAT_FLAG_MIRROR_S) != 0U) {
            s_mode |= 1;
        }
        if ((mat->flags & BOOT_MAT_FLAG_MIRROR_T) != 0U) {
            t_mode |= 1;
        }

        Boot_Dispatch_0056((s32)(uintptr_t)&mat->tex_id_hi,
                           (s32)(uintptr_t)tex_handle,
                           rem0,
                           rem1,
                           tex_w,
                           tex_h,
                           s_mode,
                           t_mode,
                           0);

        if ((mat->flags & BOOT_MAT_FLAG_OTHERMODE_TFILT) != 0U) {
            Boot_EmitRdpCmd(BOOT_RDP_CMD_SETOTHERMODE_H_TF, BOOT_RDP_OTHERMODE_H_TF_VAL);
        }

        Boot_EmitRdpCmd(BOOT_RDP_CMD_SETPRIMCOLOR | ((u32)tex_info.header->lod_frac << 8),
                        Boot_PackRgba(mat->prim_r, mat->prim_g, mat->prim_b, mat->prim_a));

        Boot_SelectTexturedCombiner(mat, tex_info.header, fog, fog_gb, color_pair);
        Boot_Update_0015(0, tex_handle);
    } else {
        Boot_EmitUntexturedState(mat, fog, fog_gb, color_pair);
    }

    Boot_UpdateGeometryMode(mat, fog);
    return 1;
}
