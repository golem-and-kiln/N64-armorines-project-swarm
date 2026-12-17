#ifndef ARMORINES_PORT_OVERLAY_H
#define ARMORINES_PORT_OVERLAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "settings.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ArmOverlayStats {
    const char *rom_id;
    const char *rom_title;
    const char *graphics_api;
    uint32_t    sample_rate;
    uint64_t    dl_count;
    uint64_t    frame_count;
    uint64_t    audio_calls;
    ArmN64Pad   pad0;
    bool        fast_forward;
} ArmOverlayStats;

enum {
    ARMORINES_OVL_FLAG_SETTINGS_DIRTY  = 1u << 0,
    ARMORINES_OVL_FLAG_APPLY_VIDEO       = 1u << 1,
    ARMORINES_OVL_FLAG_APPLY_AUDIO       = 1u << 2,
    ARMORINES_OVL_FLAG_QUICKSAVE_REQ     = 1u << 3,
    ARMORINES_OVL_FLAG_QUICKLOAD_REQ     = 1u << 4,
    ARMORINES_OVL_FLAG_RELAUNCH_ROM      = 1u << 5,
    ARMORINES_OVL_FLAG_RESET_PORT        = 1u << 6,
    ARMORINES_OVL_FLAG_QUIT_PORT         = 1u << 7,
    ARMORINES_OVL_FLAG_BUG_REPORT_REQ    = 1u << 8
};

bool ArmOverlay_Init(void);
void ArmOverlay_SetMainWindow(void *sdl_window);
void ArmOverlay_Shutdown(void);
void ArmOverlay_SetOpen(bool open);
bool ArmOverlay_IsOpen(void);
void ArmOverlay_OpenBugReportModal(void);
void ArmOverlay_SetBugReportThumbRgba(const uint8_t *rgba, int w, int h, int pitch);
bool ArmOverlay_IsBugReportOpen(void);
bool ArmOverlay_IsOverlayWindowId(unsigned window_id);

bool ArmOverlay_ProcessSdlEvent(const union SDL_Event *ev);

unsigned ArmOverlay_Render(ArmPortSettings *settings,
                           const ArmOverlayStats *stats,
                           const char *settings_path,
                           const char *reports_dir,
                           char *status_msg,
                           size_t status_cap);

/* ---- F12 Bug Report API ---- */
void ArmBugReport_Init(const char *reports_dir, const char *settings_path);
bool ArmBugReport_Begin(const uint8_t *rgba,
                        int shot_w,
                        int shot_h,
                        int shot_pitch,
                        const ArmPortSettings *settings,
                        const ArmOverlayStats *stats);
bool ArmBugReport_Save(const char *note,
                       bool include_shot,
                       bool include_audio,
                       char *out_zip_path,
                       size_t out_zip_cap);
void ArmBugReport_Cancel(void);
bool ArmBugReport_IsActive(void);
const char *ArmBugReport_ActiveId(void);
bool ArmBugReport_HasShot(void);
bool ArmBugReport_HasAudio(void);
uint64_t ArmBugReport_ShotBytes(void);
uint64_t ArmBugReport_AudioBytes(void);
uint64_t ArmBugReport_BaseBytes(void);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_OVERLAY_H */
