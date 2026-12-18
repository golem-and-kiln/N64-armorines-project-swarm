#ifndef ARMORINES_PORT_CURSOR_H
#define ARMORINES_PORT_CURSOR_H

#include <stdbool.h>
#include "port/controls.h"

#ifdef __cplusplus
extern "C" {
#endif

void ArmCursor_Init(void *sdl_window);
void ArmCursor_Shutdown(void);
void ArmCursor_SetUiActive(bool active);
bool ArmCursor_IsUiActive(void);
void ArmCursor_SetControlProfile(ArmControlProfile profile);
void ArmCursor_SetMkbProfile(bool enabled);
bool ArmCursor_IsLookCaptureEnabled(void);
void ArmCursor_NoteActivity(void);
void ArmCursor_HideImmediate(void);
void ArmCursor_Reapply(void);
void ArmCursor_Update(void);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_CURSOR_H */
