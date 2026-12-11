#ifndef ARMORINES_PORT_SAVESTATE_H
#define ARMORINES_PORT_SAVESTATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void ArmSaveState_Init(const char *save_dir);
void ArmSaveState_RequestSave(int slot);
void ArmSaveState_RequestLoad(int slot);
void ArmSaveState_PollPending(uint8_t *rdram, uint32_t current_sp);
void ArmSaveState_ServiceFromRuntime(uint8_t *rdram, uint32_t current_sp);
bool ArmSaveState_QuickSaveNow(uint8_t *rdram, int slot);
bool ArmSaveState_QuickLoadNow(uint8_t *rdram, int slot, uint32_t current_sp);
bool ArmSaveState_HasSaved(void);
bool ArmSaveState_HasLoaded(void);
bool ArmSaveState_GetPath(int slot, char *out, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_SAVESTATE_H */
