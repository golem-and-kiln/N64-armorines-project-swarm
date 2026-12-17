#include "port/cursor.h"
#include "port/controls.h"

#include <SDL.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <SDL_syswm.h>
#endif

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
constexpr int kCursorGridW = 12;
constexpr int kCursorGridH = 19;
constexpr Uint32 kIdleHideMs = 1000u;

/* Golem canonical retro pixel-art arrow: '#' = black outline, '.' = white fill, ' ' = transparent. */
constexpr const char *kCursorBitmap[kCursorGridH] = {
    "#           ",
    "##          ",
    "#.#         ",
    "#..#        ",
    "#...#       ",
    "#....#      ",
    "#.....#     ",
    "#......#    ",
    "#.......#   ",
    "#........#  ",
    "#.........# ",
    "#..........#",
    "#......#####",
    "#...#..#    ",
    "#..# #..#   ",
    "#.#  #..#   ",
    "##    #..#  ",
    "      #..#  ",
    "       ##   ",
};

SDL_Window *g_window = nullptr;
SDL_Cursor *g_cursor = nullptr;
SDL_Cursor *g_blank_cursor = nullptr;
std::atomic<bool> g_ui_active{false};
std::atomic<int> g_control_profile{ARMORINES_PROFILE_RETRO_N64};
std::atomic<bool> g_look_capture{false};
bool g_has_activity = false;
Uint32 g_last_activity_ticks = 0u;
int g_last_poll_mx = -99999;
int g_last_poll_my = -99999;
Uint32 g_last_poll_mbtn = 0u;

static void ensure_blank_cursor() {
    if (g_blank_cursor) {
        return;
    }
    SDL_Surface *bsurf = SDL_CreateRGBSurfaceWithFormat(0, 1, 1, 32, SDL_PIXELFORMAT_RGBA32);
    if (bsurf) {
        if (SDL_MUSTLOCK(bsurf)) {
            SDL_LockSurface(bsurf);
        }
        *static_cast<Uint32 *>(bsurf->pixels) = SDL_MapRGBA(bsurf->format, 0, 0, 0, 0);
        if (SDL_MUSTLOCK(bsurf)) {
            SDL_UnlockSurface(bsurf);
        }
        g_blank_cursor = SDL_CreateColorCursor(bsurf, 0, 0);
        SDL_FreeSurface(bsurf);
    }
    if (!g_blank_cursor) {
        static const Uint8 zero_data[1] = {0};
        static const Uint8 zero_mask[1] = {0};
        g_blank_cursor = SDL_CreateCursor(zero_data, zero_mask, 8, 1, 0, 0);
    }
}

static bool window_is_focused_topmost(SDL_Window *win) {
    if (!win) return false;
    const uint32_t flags = SDL_GetWindowFlags(win);
    if ((flags & SDL_WINDOW_INPUT_FOCUS) == 0 || (flags & SDL_WINDOW_MINIMIZED) != 0) {
        return false;
    }
#ifdef _WIN32
    SDL_SysWMinfo wm{};
    SDL_VERSION(&wm.version);
    if (SDL_GetWindowWMInfo(win, &wm) && wm.info.win.window) {
        HWND fg = GetForegroundWindow();
        if (fg != wm.info.win.window) {
            return false;
        }
    }
#endif
    return true;
}

static void apply_cursor_mode(bool want_relative_look) {
    ensure_blank_cursor();
    const bool currently_rel = (SDL_GetRelativeMouseMode() == SDL_TRUE);
    if (want_relative_look != currently_rel) {
        SDL_SetRelativeMouseMode(want_relative_look ? SDL_TRUE : SDL_FALSE);
        ArmControls_FlushMouseDelta();
        if (want_relative_look) {
            if (g_blank_cursor) {
                SDL_SetCursor(g_blank_cursor);
            }
            SDL_ShowCursor(SDL_DISABLE);
        } else {
            if (g_window) {
                int mx = 0, my = 0, ww = 0, wh = 0;
                SDL_GetMouseState(&mx, &my);
                SDL_GetWindowSize(g_window, &ww, &wh);
                ArmControls_FeedMousePosition(static_cast<float>(mx), static_cast<float>(my), ww, wh);
            }
            ArmCursor_NoteActivity();
        }
    }
    g_look_capture.store(want_relative_look, std::memory_order_release);

    if (want_relative_look) {
        if (g_blank_cursor) {
            SDL_SetCursor(g_blank_cursor);
        }
        SDL_ShowCursor(SDL_DISABLE);
        return;
    }

    int mx = 0;
    int my = 0;
    const Uint32 btn = SDL_GetMouseState(&mx, &my);
    if (g_last_poll_mx == -99999) {
        g_last_poll_mx = mx;
        g_last_poll_my = my;
        g_last_poll_mbtn = btn;
    } else if (std::abs(mx - g_last_poll_mx) > 2 || std::abs(my - g_last_poll_my) > 2 || btn != g_last_poll_mbtn) {
        g_last_poll_mx = mx;
        g_last_poll_my = my;
        g_last_poll_mbtn = btn;
        ArmCursor_NoteActivity();
    }

    const Uint32 now = SDL_GetTicks();
    const bool idle_hidden = !g_has_activity || ((now - g_last_activity_ticks) >= kIdleHideMs);
    if (idle_hidden) {
        if (g_blank_cursor) {
            SDL_SetCursor(g_blank_cursor);
        }
        SDL_ShowCursor(SDL_DISABLE);
    } else {
        if (g_cursor && SDL_GetCursor() != g_cursor) {
            SDL_SetCursor(g_cursor);
        }
        if (SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE) {
            SDL_ShowCursor(SDL_ENABLE);
        }
    }
}
} // namespace

void ArmCursor_NoteActivity(void) {
    g_last_activity_ticks = SDL_GetTicks();
    g_has_activity = true;
}

void ArmCursor_HideImmediate(void) {
    g_has_activity = false;
    g_last_activity_ticks = 0u;
    g_last_poll_mbtn = SDL_GetMouseState(&g_last_poll_mx, &g_last_poll_my);
    ensure_blank_cursor();
    if (g_blank_cursor) {
        SDL_SetCursor(g_blank_cursor);
    }
    SDL_ShowCursor(SDL_DISABLE);
}

void ArmCursor_Reapply(void) {
    ensure_blank_cursor();
    const bool idle_hidden = g_look_capture.load(std::memory_order_acquire) ||
                             !g_has_activity || ((SDL_GetTicks() - g_last_activity_ticks) >= kIdleHideMs);
    if (idle_hidden) {
        if (g_blank_cursor) {
            SDL_SetCursor(g_blank_cursor);
        }
        SDL_ShowCursor(SDL_DISABLE);
    } else if (g_cursor) {
        SDL_SetCursor(g_cursor);
        SDL_ShowCursor(SDL_ENABLE);
    }
}

void ArmCursor_Init(void *sdl_window) {
    ArmCursor_Shutdown();
    g_window = static_cast<SDL_Window *>(sdl_window);
    g_ui_active.store(false, std::memory_order_release);
    g_look_capture.store(false, std::memory_order_release);

    int desktop_h = 1080;
    SDL_DisplayMode dm{};
    if (SDL_GetDesktopDisplayMode(0, &dm) == 0 && dm.h > 0) {
        desktop_h = dm.h;
    }

    const int block_px = (desktop_h > 1200) ? 3 : 2;
    const int w = kCursorGridW * block_px;
    const int h = kCursorGridH * block_px;
    /* Pad to square power-of-two dimensions (32x32 or 64x64) so Windows DWM keeps the hardware cursor active. */
    const int surf_dim = (w <= 32 && h <= 32) ? 32 : 64;

    SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormat(0, surf_dim, surf_dim, 32, SDL_PIXELFORMAT_RGBA32);
    if (surf) {
        const Uint32 black = SDL_MapRGBA(surf->format, 0, 0, 0, 255);
        const Uint32 white = SDL_MapRGBA(surf->format, 255, 255, 255, 255);
        const Uint32 clear = SDL_MapRGBA(surf->format, 0, 0, 0, 0);

        if (SDL_MUSTLOCK(surf)) {
            SDL_LockSurface(surf);
        }

        auto *base = static_cast<uint8_t *>(surf->pixels);
        for (int py = 0; py < surf_dim; ++py) {
            auto *row_dst = reinterpret_cast<Uint32 *>(base + py * surf->pitch);
            for (int px = 0; px < surf_dim; ++px) {
                row_dst[px] = clear;
            }
        }
        for (int gy = 0; gy < kCursorGridH; ++gy) {
            const char *row = kCursorBitmap[gy];
            for (int gx = 0; gx < kCursorGridW; ++gx) {
                const char ch = row[gx];
                const Uint32 color = (ch == '#') ? black : (ch == '.') ? white : clear;
                for (int sy = 0; sy < block_px; ++sy) {
                    auto *dst = reinterpret_cast<Uint32 *>(base + (gy * block_px + sy) * surf->pitch);
                    for (int sx = 0; sx < block_px; ++sx) {
                        dst[gx * block_px + sx] = color;
                    }
                }
            }
        }

        if (SDL_MUSTLOCK(surf)) {
            SDL_UnlockSurface(surf);
        }

        g_cursor = SDL_CreateColorCursor(surf, 0, 0);
        SDL_FreeSurface(surf);
    }

    ensure_blank_cursor();
    if (g_blank_cursor) {
        SDL_SetCursor(g_blank_cursor);
    } else if (g_cursor) {
        SDL_SetCursor(g_cursor);
    }
    g_has_activity = false;
    g_last_activity_ticks = 0u;
    g_last_poll_mx = -99999;
    g_last_poll_my = -99999;
    g_last_poll_mbtn = 0u;
    SDL_ShowCursor(SDL_DISABLE);
}

void ArmCursor_Shutdown(void) {
    if (SDL_GetRelativeMouseMode() == SDL_TRUE) {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
    if (g_cursor) {
        SDL_SetCursor(SDL_GetDefaultCursor());
        SDL_FreeCursor(g_cursor);
        g_cursor = nullptr;
    }
    if (g_blank_cursor) {
        SDL_FreeCursor(g_blank_cursor);
        g_blank_cursor = nullptr;
    }
    SDL_ShowCursor(SDL_ENABLE);
    g_look_capture.store(false, std::memory_order_release);
    g_has_activity = false;
    g_last_activity_ticks = 0u;
    g_last_poll_mx = -99999;
    g_last_poll_my = -99999;
    g_last_poll_mbtn = 0u;
    g_window = nullptr;
}

void ArmCursor_SetUiActive(bool active) {
    g_ui_active.store(active, std::memory_order_release);
    if (active) {
        apply_cursor_mode(false);
    }
}

bool ArmCursor_IsUiActive(void) {
    return g_ui_active.load(std::memory_order_acquire);
}

void ArmCursor_SetControlProfile(ArmControlProfile profile) {
    g_control_profile.store(static_cast<int>(profile), std::memory_order_release);
}

void ArmCursor_SetMkbProfile(bool enabled) {
    ArmCursor_SetControlProfile(enabled ? ARMORINES_PROFILE_MOUSE_KEYBOARD : ARMORINES_PROFILE_RETRO_N64);
}

bool ArmCursor_IsLookCaptureEnabled(void) {
    return g_look_capture.load(std::memory_order_acquire);
}

void ArmCursor_Update(void) {
    if (!g_window) {
        apply_cursor_mode(false);
        return;
    }

    const ArmControlProfile profile = static_cast<ArmControlProfile>(g_control_profile.load(std::memory_order_acquire));
    const bool overlay_open = g_ui_active.load(std::memory_order_acquire);
    const bool focused = window_is_focused_topmost(g_window);
    const bool in_menu = ArmControls_IsMenuMode();
    const bool in_fps_gameplay = ArmControls_IsFpsGameplay();
    const bool want_rel = ArmControls_ShouldCaptureRelativeMouse(
        profile, overlay_open, focused, in_fps_gameplay, in_menu);
    apply_cursor_mode(want_rel);
}
