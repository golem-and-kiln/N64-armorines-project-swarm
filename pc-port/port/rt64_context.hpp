#ifndef ARMORINES_PORT_RT64_CONTEXT_HPP
#define ARMORINES_PORT_RT64_CONTEXT_HPP

#include "port/settings.h"
#include <ultramodern/renderer_context.hpp>

#include <cstdint>
#include <vector>

void ArmRenderer_SetVideoSettings(const ArmVideoSettings *vs);
void ArmRenderer_SetDataDir(const char *dir);
float ArmRenderer_GetWidescreenAspectScale(void);
const char *ArmRenderer_GetChosenApiName(void);
uint64_t ArmRenderer_GetDlCount(void);
uint64_t ArmRenderer_GetFrameCount(void);
uint32_t ArmRenderer_GetScreenUpdates(void);
uint32_t ArmRenderer_GetScreenFb(void);
bool ArmRenderer_CaptureScreenshot(std::vector<uint8_t> &out_rgba, int &out_w, int &out_h, int &out_pitch);
ultramodern::renderer::callbacks_t armorines_get_renderer_callbacks(void);

#endif /* ARMORINES_PORT_RT64_CONTEXT_HPP */
