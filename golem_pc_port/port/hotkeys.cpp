#include "port/hotkeys.h"
#include "golem_overlay/golem_overlay.h"
#include <SDL.h>

ArmHotkeyAction ArmHotkeys_FromKeyDown(const SDL_KeyboardEvent *ev) {
    if (!ev || ev->repeat != 0) {
        return ARMORINES_HK_NONE;
    }

    const SDL_Scancode sc = ev->keysym.scancode;
    const SDL_Keycode sym = ev->keysym.sym;
    const uint16_t mod = ev->keysym.mod;
    const bool alt = (mod & KMOD_ALT) != 0;
    const bool ctrl = (mod & KMOD_CTRL) != 0;
    const bool shift = (mod & KMOD_SHIFT) != 0;

    if (!ctrl && !alt && !shift) {
        switch (sc) {
        case SDL_SCANCODE_F5:  return ARMORINES_HK_QUICKSAVE;
        case SDL_SCANCODE_F8:  return ARMORINES_HK_FAST_FORWARD;
        case SDL_SCANCODE_F9:  return ARMORINES_HK_QUICKLOAD;
        case SDL_SCANCODE_F1:  return ARMORINES_HK_TOGGLE_SETTINGS;
        case SDL_SCANCODE_F11: return ARMORINES_HK_TOGGLE_FULLSCREEN;
        case SDL_SCANCODE_F12:
            return GolemOverlay_IsBugReportingEnabled() ? ARMORINES_HK_BUG_REPORT : ARMORINES_HK_NONE;
        default: break;
        }
        if (sym == SDLK_p) {
            return ARMORINES_HK_PAUSE_MUTE;
        }
    }

    if (alt && !ctrl && (sym == SDLK_RETURN || sym == SDLK_KP_ENTER)) {
        return ARMORINES_HK_TOGGLE_FULLSCREEN;
    }
    if (ctrl && !alt && sym == SDLK_q) {
        return ARMORINES_HK_EXIT;
    }
    return ARMORINES_HK_NONE;
}

const char *ArmHotkeys_ActionName(ArmHotkeyAction action) {
    switch (action) {
    case ARMORINES_HK_QUICKSAVE:         return "Quicksave (F5)";
    case ARMORINES_HK_QUICKLOAD:         return "Quickload (F9)";
    case ARMORINES_HK_TOGGLE_SETTINGS:   return "Toggle Settings (F1)";
    case ARMORINES_HK_FAST_FORWARD:      return "Fast Forward (F8)";
    case ARMORINES_HK_TOGGLE_FULLSCREEN: return "Toggle Fullscreen (F11 / Alt+Enter)";
    case ARMORINES_HK_PAUSE_MUTE:        return "Mute Audio (P)";
    case ARMORINES_HK_BUG_REPORT:        return "Report Bug (F12)";
    case ARMORINES_HK_EXIT:              return "Exit (Ctrl+Q)";
    default:                             return "None";
    }
}
