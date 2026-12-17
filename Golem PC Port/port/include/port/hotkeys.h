#ifndef ARMORINES_PORT_HOTKEYS_H
#define ARMORINES_PORT_HOTKEYS_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ArmHotkeyAction {
    ARMORINES_HK_NONE = 0,
    ARMORINES_HK_QUICKSAVE,          /* F5  */
    ARMORINES_HK_QUICKLOAD,          /* F9  */
    ARMORINES_HK_TOGGLE_SETTINGS,    /* F1  */
    ARMORINES_HK_FAST_FORWARD,       /* F8  */
    ARMORINES_HK_TOGGLE_FULLSCREEN,  /* F11 / Alt+Enter */
    ARMORINES_HK_PAUSE_MUTE,         /* P   */
    ARMORINES_HK_BUG_REPORT,         /* F12 */
    ARMORINES_HK_EXIT                /* Ctrl+Q */
} ArmHotkeyAction;

typedef struct SDL_KeyboardEvent SDL_KeyboardEvent;

ArmHotkeyAction ArmHotkeys_FromKeyDown(const SDL_KeyboardEvent *ev);
const char *ArmHotkeys_ActionName(ArmHotkeyAction action);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_HOTKEYS_H */
