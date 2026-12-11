#ifndef ARMORINES_PORT_SETTINGS_H
#define ARMORINES_PORT_SETTINGS_H

#include <stdbool.h>
#include "controls.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ARMORINES_SETTINGS_VERSION 8

typedef struct ArmVideoSettings {
    char  graphics_api[16];     /* "auto", "vulkan", "d3d12" */
    int   display_mode;         /* 0=Windowed, 1=Borderless, 2=Fullscreen */
    bool  widescreen;           /* true = 16:9, false = 4:3 */
    bool  enhanced_visuals;     /* true = 32-bit Hi-Res */
    bool  native_res;           /* true = Desktop Native */
    int   width;                /* custom width (0 = auto/native) */
    int   height;               /* custom height (0 = auto/native) */
    int   internal_scale;       /* 1..4 */
    bool  vsync;                /* true */
    int   fps_cap;              /* 0 (unlimited/native), 30, 60, 120, etc. */
    int   msaa;                 /* 1, 2, 4, 8 */
    int   texture_filter;       /* 0=Smooth (Bilinear), 1=Sharp (Nearest) */
    float sharpen;              /* 0.0 - 1.0 */
} ArmVideoSettings;

typedef struct ArmAudioSettings {
    int  master_volume;         /* 0 - 100 */
    bool mute;
} ArmAudioSettings;

typedef struct ArmPortSettings {
    int              version;
    char             rom_path[512];
    float            fast_forward_speed;
    bool             pause_while_open;
    ArmControlConfig controls;
    ArmVideoSettings video;
    ArmAudioSettings audio;
} ArmPortSettings;

const char *port_default_rom_path(void);
void port_ensure_dir(const char *dir);
void port_settings_default(ArmPortSettings *s);
bool port_settings_load(const char *path, ArmPortSettings *out);
bool port_settings_save(const char *path, const ArmPortSettings *s);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_SETTINGS_H */
