#include "port/settings.h"
#include "port/controls.h"
#include "port/overlay.h"
#include "port/savestate.h"
#include "port/menu_mouse.h"
#include "port/cursor.h"
#include "port/hotkeys.h"
#include "port/bug_media.h"
#include "rt64_context.hpp"

#include "../recomp/generated/funcs.h"

#include "librecomp/game.hpp"
#include "librecomp/rsp.hpp"
#include "ultramodern/ultramodern.hpp"
#include "ultramodern/config.hpp"
#include "ultramodern/events.hpp"
#include "ultramodern/error_handling.hpp"
#include "ultramodern/threads.hpp"
#include "xxHash/xxh3.h"

#include <SDL.h>
#include <SDL_syswm.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#else
#include <unistd.h>
#endif

void armorines_overlays_register(void);
void armorines_overlays_ensure_main_loaded(void);
void ArmAudio_SetControls(int master_volume, bool mute);
void ArmAudio_SetPaused(bool paused);
uint32_t ArmAudio_GetSampleRate(void);
uint64_t ArmAudio_GetCallCount(void);
uint64_t ArmAudio_GetTotalFramesQueued(void);
double ArmAudio_GetRecentRms(void);
size_t ArmAudio_CopyRecentPcm(int16_t *dst, size_t max_frames, int *out_rate_hz);
void ArmAudio_Shutdown(void);
ultramodern::audio_callbacks_t armorines_get_audio_callbacks(void);
void ArmInputBridge_SetConfig(const ArmControlConfig *cfg);
void ArmInputBridge_SetRuntimeState(uint8_t *rdram, bool widescreen, bool overlay_open);
ultramodern::input::callbacks_t armorines_get_input_callbacks(void);
RspExitReason rsp_aspmain(uint8_t *rdram, uint32_t ucode_addr);

namespace {
ArmPortSettings g_settings{};
std::string g_userdata_dir = "userdata";
std::string g_settings_path = "userdata/settings.json";
std::string g_memcard_dir = "userdata/memcard";
std::string g_savestate_dir = "userdata/savestates";
std::string g_reports_dir = "userdata/reports";
std::string g_rt64_dir = "userdata/rt64";
std::string g_rom_id = "NARE";
std::string g_rom_title = "ARMORINES";
char g_status_msg[512] = "";

SDL_Window *g_window = nullptr;
std::atomic<uint8_t *> g_rdram_ptr{nullptr};
std::atomic<bool> g_game_started_called{false};
std::atomic<bool> g_fast_forward{false};
std::atomic<bool> g_reset_requested{false};
std::atomic<uint64_t> g_vi_count{0};

int g_smoke_seconds = 0;
bool g_smoke_auto_input = false;
bool g_test_savestate = false;
bool g_test_bug_report = false;
bool g_ss_saved = false;
bool g_ss_loaded = false;
bool g_bug_saved = false;
bool g_headless = false;
std::string g_smoke_shots_dir;
std::string g_cli_rom_override;
std::string g_cli_backend_override;
std::chrono::steady_clock::time_point g_boot_time;

#ifdef _WIN32
static LONG CALLBACK arm_veh_handler(PEXCEPTION_POINTERS ep) {
    if (ep && ep->ExceptionRecord && ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) {
        const ULONG_PTR rip = reinterpret_cast<ULONG_PTR>(ep->ExceptionRecord->ExceptionAddress);
        const ULONG_PTR addr = (ep->ExceptionRecord->NumberParameters >= 2) ? ep->ExceptionRecord->ExceptionInformation[1] : 0;
        const uintptr_t rdram_base = reinterpret_cast<uintptr_t>(g_rdram_ptr.load(std::memory_order_relaxed));
        const HMODULE mod = GetModuleHandleA(nullptr);
        const uintptr_t mod_base = reinterpret_cast<uintptr_t>(mod);
        fprintf(stderr, "[CRASH] AV op=%llu addr=0x%llX (rdram+0x%llX) rip=0x%llX (exe+0x%llX)\n",
                static_cast<unsigned long long>(ep->ExceptionRecord->NumberParameters >= 1 ? ep->ExceptionRecord->ExceptionInformation[0] : 0),
                static_cast<unsigned long long>(addr),
                rdram_base ? static_cast<unsigned long long>(addr - rdram_base) : 0ull,
                static_cast<unsigned long long>(rip),
                mod_base ? static_cast<unsigned long long>(rip - mod_base) : 0ull);
        fflush(stderr);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

static void enable_per_monitor_dpi_awareness(void) {
    typedef BOOL(WINAPI *PFN_SetProcessDpiAwarenessContext)(HANDLE);
    HMODULE user32 = GetModuleHandleA("user32.dll");
    if (user32) {
        auto fn = reinterpret_cast<PFN_SetProcessDpiAwarenessContext>(
            GetProcAddress(user32, "SetProcessDpiAwarenessContext"));
        if (fn && fn(reinterpret_cast<HANDLE>(static_cast<intptr_t>(-4)))) {
            return;
        }
    }
    SetProcessDPIAware();
}
#endif

static void resolve_userdata_paths(const char *argv0) {
    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path base = fs::current_path(ec);
    if (argv0 && argv0[0]) {
        fs::path exe = fs::weakly_canonical(fs::path(reinterpret_cast<const char8_t *>(argv0)), ec);
        if (!ec && exe.has_parent_path()) {
            fs::path p = exe.parent_path();
            if (fs::exists(p / "userdata", ec)) {
                base = p;
            } else if (p.has_parent_path() && fs::exists(p.parent_path() / "userdata", ec)) {
                base = p.parent_path();
            }
        }
    }
    auto u8str = [](const fs::path &p) -> std::string {
        auto s = p.u8string();
        return std::string(reinterpret_cast<const char *>(s.data()), s.size());
    };
    g_userdata_dir = u8str(base / "userdata");
    g_settings_path = u8str(base / "userdata" / "settings.json");
    g_memcard_dir = u8str(base / "userdata" / "memcard");
    g_savestate_dir = u8str(base / "userdata" / "savestates");
    g_reports_dir = u8str(base / "userdata" / "reports");
    g_rt64_dir = u8str(base / "userdata" / "rt64");

    port_ensure_dir(g_userdata_dir.c_str());
    port_ensure_dir(g_memcard_dir.c_str());
    port_ensure_dir(g_savestate_dir.c_str());
    port_ensure_dir(g_reports_dir.c_str());
    port_ensure_dir(g_rt64_dir.c_str());
}

static std::string find_default_rom(const char *exe_path) {
    namespace fs = std::filesystem;
    std::vector<fs::path> candidates;
    if (!g_cli_rom_override.empty()) {
        candidates.emplace_back(reinterpret_cast<const char8_t *>(g_cli_rom_override.c_str()));
    }
    if (g_settings.rom_path[0]) {
        candidates.emplace_back(reinterpret_cast<const char8_t *>(g_settings.rom_path));
    }
    const char *default_rom = port_default_rom_path();
    if (default_rom && default_rom[0]) {
        candidates.emplace_back(reinterpret_cast<const char8_t *>(default_rom));
    }

    fs::path exe_dir = ".";
    if (exe_path && exe_path[0]) {
        exe_dir = fs::path(reinterpret_cast<const char8_t *>(exe_path)).parent_path();
        if (exe_dir.empty()) exe_dir = ".";
    }
    const fs::path port_root = fs::path(reinterpret_cast<const char8_t *>(g_userdata_dir.c_str())).parent_path();
    const fs::path rel_n64_from_port = port_root / ".." / ".." / "roms" / "n64";
    const fs::path rel_n64_from_exe = exe_dir.parent_path() / ".." / ".." / "roms" / "n64";

    const char *names[] = {
        "Armorines - Project S.W.A.R.M. (U) [!].z64",
        "Armorines - Project S.W.A.R.M. (U) [!].v64",
        "Armorines - Project S.W.A.R.M. (U) [!].n64",
        "armorines.z64"
    };
    for (const char *n : names) {
        candidates.emplace_back(n);
        candidates.emplace_back(exe_dir / n);
        candidates.emplace_back(exe_dir.parent_path() / n);
        candidates.emplace_back(rel_n64_from_port / n);
        candidates.emplace_back(rel_n64_from_exe / n);
    }

    for (const auto &p : candidates) {
        std::error_code ec;
        if (!p.empty() && fs::exists(p, ec) && fs::is_regular_file(p, ec)) {
            auto s = fs::weakly_canonical(p, ec).u8string();
            return std::string(reinterpret_cast<const char *>(s.data()), s.size());
        }
    }
    return "";
}

static bool load_file_bytes(const std::string &path, std::vector<uint8_t> &out) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f.is_open()) return false;
    const std::streamsize sz = f.tellg();
    if (sz <= 0) return false;
    out.resize(static_cast<size_t>(sz));
    f.seekg(0, std::ios::beg);
    return static_cast<bool>(f.read(reinterpret_cast<char *>(out.data()), sz));
}

static void normalize_rom_to_z64(std::vector<uint8_t> &rom) {
    if (rom.size() < 4) return;
    if (rom[0] == 0x37 && rom[1] == 0x80 && rom[2] == 0x40 && rom[3] == 0x12) {
        for (size_t i = 0; i + 1 < rom.size(); i += 2) {
            std::swap(rom[i], rom[i + 1]);
        }
    } else if (rom[0] == 0x40 && rom[1] == 0x12 && rom[2] == 0x37 && rom[3] == 0x80) {
        for (size_t i = 0; i + 3 < rom.size(); i += 4) {
            std::swap(rom[i], rom[i + 3]);
            std::swap(rom[i + 1], rom[i + 2]);
        }
    }
}

static void arm_update_gfx(void *);

static ultramodern::gfx_callbacks_t make_gfx_callbacks(ultramodern::renderer::WindowHandle wh) {
    static ultramodern::renderer::WindowHandle s_wh{};
    s_wh = wh;
    ultramodern::gfx_callbacks_t cb{};
    cb.create_gfx = []() -> void * {
        return reinterpret_cast<void *>(1);
    };
    cb.create_window = [](void *) -> ultramodern::renderer::WindowHandle {
        return s_wh;
    };
    cb.update_gfx = arm_update_gfx;
    return cb;
}

static ultramodern::events::callbacks_t make_events_callbacks(void) {
    ultramodern::events::callbacks_t cb{};
    cb.vi_callback = []() {
        g_vi_count.fetch_add(1, std::memory_order_relaxed);
    };
    cb.gfx_init_callback = []() {};
    return cb;
}

static ultramodern::error_handling::callbacks_t make_error_callbacks(void) {
    ultramodern::error_handling::callbacks_t cb{};
    cb.message_box = [](const char *msg) {
        fprintf(stderr, "[N64Error] %s\n", msg ? msg : "(null)");
    };
    return cb;
}

static ultramodern::threads::callbacks_t make_thread_callbacks(void) {
    ultramodern::threads::callbacks_t cb{};
    cb.get_game_thread_name = [](const OSThread *) -> std::string {
        return "ArmorinesGameThread";
    };
    return cb;
}

static RspExitReason arm_run_rsp_task(uint8_t *rdram, uint32_t ucode_addr) {
    return rsp_aspmain(rdram, ucode_addr);
}

static recomp::rsp::callbacks_t make_rsp_callbacks(void) {
    recomp::rsp::callbacks_t cb{};
    cb.get_rsp_microcode = [](const OSTask *task) -> RspUcodeFunc * {
        if (!task) return nullptr;
        if (task->t.type == M_AUDTASK) {
            return arm_run_rsp_task;
        }
        return nullptr;
    };
    return cb;
}

static void on_game_init(uint8_t *rdram, recomp_context *ctx) {
    g_rdram_ptr.store(rdram, std::memory_order_release);
    if (ctx) {
        cop0_status_write(ctx, ctx->status_reg | 0x04000000u);
    }
    armorines_overlays_ensure_main_loaded();
    fprintf(stderr, "[Boot] Armorines runtime initialized (rdram=%p)\n", static_cast<void *>(rdram));
}

static void on_thread_create(uint8_t *rdram, recomp_context *ctx) {
    if (!g_rdram_ptr.load(std::memory_order_acquire) && rdram) {
        g_rdram_ptr.store(rdram, std::memory_order_release);
    }
    if (ctx) {
        cop0_status_write(ctx, ctx->status_reg | 0x04000000u);
    }
}

static int compute_window_w(int scale, bool widescreen) {
    const int base_h = 240 * std::clamp(scale, 1, 4);
    return widescreen ? ((base_h * 16) / 9) : ((base_h * 4) / 3);
}

static void sync_ultramodern_gfx_config(void) {
    ultramodern::renderer::GraphicsConfig gc{};
    gc.developer_mode = false;
    gc.res_option = ultramodern::renderer::Resolution::Auto;
    gc.wm_option = (g_settings.video.display_mode == 2)
        ? ultramodern::renderer::WindowMode::Fullscreen
        : ultramodern::renderer::WindowMode::Windowed;
    gc.hr_option = g_settings.video.widescreen
        ? ultramodern::renderer::HUDRatioMode::Clamp16x9
        : ultramodern::renderer::HUDRatioMode::Original;
    gc.api_option = (strcmp(g_settings.video.graphics_api, "d3d12") == 0)
        ? ultramodern::renderer::GraphicsApi::D3D12
        : (strcmp(g_settings.video.graphics_api, "auto") == 0
            ? ultramodern::renderer::GraphicsApi::Auto
            : ultramodern::renderer::GraphicsApi::Vulkan);
    gc.ar_option = g_settings.video.widescreen
        ? ultramodern::renderer::AspectRatio::Expand
        : ultramodern::renderer::AspectRatio::Original;
    gc.msaa_option = (g_settings.video.msaa == 2) ? ultramodern::renderer::Antialiasing::MSAA2X
                   : (g_settings.video.msaa == 4) ? ultramodern::renderer::Antialiasing::MSAA4X
                   : (g_settings.video.msaa == 8) ? ultramodern::renderer::Antialiasing::MSAA8X
                   : ultramodern::renderer::Antialiasing::None;
    gc.rr_option = ultramodern::renderer::RefreshRate::Original;
    gc.rr_manual_value = 0;
    gc.hpfb_option = g_settings.video.enhanced_visuals
        ? ultramodern::renderer::HighPrecisionFramebuffer::On
        : ultramodern::renderer::HighPrecisionFramebuffer::Off;
    gc.ds_option = 1;
    ultramodern::renderer::set_graphics_config(gc);
}

static void resolve_desktop_display_mode(int disp_idx, int *out_w, int *out_h) {
    if (const char *dw = std::getenv("GOLEM_DISPLAY_WIDTH")) {
        if (const char *dh = std::getenv("GOLEM_DISPLAY_HEIGHT")) {
            const int ew = std::atoi(dw);
            const int eh = std::atoi(dh);
            if (ew >= 320 && eh >= 240) {
                if (out_w) *out_w = ew;
                if (out_h) *out_h = eh;
                return;
            }
        }
    }
    SDL_DisplayMode dm{};
    if (SDL_GetDesktopDisplayMode(disp_idx, &dm) == 0 && dm.w > 0 && dm.h > 0) {
        if (out_w) *out_w = dm.w;
        if (out_h) *out_h = dm.h;
        return;
    }
    if (out_w) *out_w = 1280;
    if (out_h) *out_h = 720;
}

static void apply_window_video_mode(void) {
    if (!g_window) return;
    int desk_w = 1280, desk_h = 720;
    resolve_desktop_display_mode(0, &desk_w, &desk_h);

    if (g_settings.video.display_mode == 2) {
        SDL_SetWindowFullscreen(g_window, SDL_WINDOW_FULLSCREEN_DESKTOP);
    } else if (g_settings.video.display_mode == 1) {
        SDL_SetWindowFullscreen(g_window, 0);
        SDL_SetWindowBordered(g_window, SDL_FALSE);
        const int w = (!g_settings.video.native_res && g_settings.video.width > 0) ? g_settings.video.width : desk_w;
        const int h = (!g_settings.video.native_res && g_settings.video.height > 0) ? g_settings.video.height : desk_h;
        SDL_SetWindowSize(g_window, w, h);
        SDL_SetWindowPosition(g_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    } else {
        SDL_SetWindowFullscreen(g_window, 0);
        SDL_SetWindowBordered(g_window, SDL_TRUE);
        const int h = (!g_settings.video.native_res && g_settings.video.height > 0) ? g_settings.video.height
                                                                                  : (240 * std::clamp(g_settings.video.internal_scale, 1, 4));
        const int w = (!g_settings.video.native_res && g_settings.video.width > 0) ? g_settings.video.width
                                                                                 : compute_window_w(g_settings.video.internal_scale, g_settings.video.widescreen);
        SDL_SetWindowSize(g_window, w, h);
        SDL_SetWindowPosition(g_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
}

static ArmOverlayStats make_overlay_stats(void) {
    ArmOverlayStats stats{};
    stats.rom_id = g_rom_id.c_str();
    stats.rom_title = g_rom_title.c_str();
    stats.graphics_api = ArmRenderer_GetChosenApiName();
    stats.sample_rate = ArmAudio_GetSampleRate();
    stats.dl_count = ArmRenderer_GetDlCount();
    stats.frame_count = ArmRenderer_GetFrameCount();
    stats.audio_calls = ArmAudio_GetCallCount();
    ArmControls_GetN64Pad(0, &stats.pad0);
    stats.fast_forward = g_fast_forward.load();
    return stats;
}

static bool g_pending_bug_capture = false;
static uint64_t g_pending_bug_start_frame = 0;
static uint32_t g_pending_bug_start_ms = 0;

static void capture_bug_report_now(const char *auto_note, char *out_zip, size_t out_cap) {
    std::vector<uint8_t> shot;
    int shot_w = 0, shot_h = 0, shot_pitch = 0;
    ArmRenderer_CaptureScreenshot(shot, shot_w, shot_h, shot_pitch);

    const ArmOverlayStats stats = make_overlay_stats();
    ArmBugReport_Begin(
        !shot.empty() ? shot.data() : nullptr,
        shot_w,
        shot_h,
        shot_pitch,
        &g_settings,
        &stats);

    if (auto_note) {
        g_bug_saved = ArmBugReport_Save(auto_note, !shot.empty(), true, out_zip, out_cap);
        if (g_bug_saved && out_zip && out_zip[0]) {
            std::error_code ec;
            const auto sz = std::filesystem::file_size(out_zip, ec);
            if (!ec && sz > 0) {
                std::filesystem::remove(out_zip, ec);
                fprintf(stderr, "[Smoke] BugReport Save OK (%llu bytes, auto-cleaned)\n",
                        static_cast<unsigned long long>(sz));
            } else {
                g_bug_saved = false;
                fprintf(stderr, "[Smoke] BugReport Save FAIL (missing/empty ZIP: %s)\n", out_zip);
            }
        }
    } else {
        ArmOverlay_OpenBugReportModal();
        if (!shot.empty() && shot_w > 0 && shot_h > 0 && shot_pitch > 0) {
            ArmOverlay_SetBugReportThumbRgba(shot.data(), shot_w, shot_h, shot_pitch);
        } else {
            ArmOverlay_SetBugReportThumbRgba(nullptr, 0, 0, 0);
        }
    }
}

static void request_deferred_bug_capture(void) {
    if (ArmOverlay_IsOpen()) {
        ArmOverlay_SetOpen(false);
    }
    ultramodern::set_paused(false);
    ArmAudio_SetPaused(false);
    g_pending_bug_capture = true;
    g_pending_bug_start_frame = ArmRenderer_GetFrameCount();
    g_pending_bug_start_ms = SDL_GetTicks();
}

static void save_smoke_shot(const std::string &dir, int sec_tag) {
    if (dir.empty()) return;
    port_ensure_dir(dir.c_str());
    std::vector<uint8_t> shot;
    int w = 0, h = 0, pitch = 0;
    if (!ArmRenderer_CaptureScreenshot(shot, w, h, pitch) || shot.empty() || w <= 0 || h <= 0) {
        return;
    }
    std::vector<uint32_t> tight(static_cast<size_t>(w) * static_cast<size_t>(h));
    for (int y = 0; y < h; y++) {
        memcpy(&tight[static_cast<size_t>(y) * static_cast<size_t>(w)],
               shot.data() + static_cast<size_t>(y) * static_cast<size_t>(pitch),
               static_cast<size_t>(w) * 4u);
    }
    char path[512];
    snprintf(path, sizeof(path), "%s/smoke_%02ds.jpg", dir.c_str(), sec_tag);
    port_bug_write_jpeg(path, tight.data(), static_cast<uint32_t>(w), static_cast<uint32_t>(h),
                        1280u, 720u, 92, 0u);
}

static void handle_sdl_key_event(const SDL_KeyboardEvent &kev, bool down) {
    if (down) {
        const ArmHotkeyAction hk = ArmHotkeys_FromKeyDown(&kev);
        switch (hk) {
        case ARMORINES_HK_TOGGLE_SETTINGS:
            ArmOverlay_SetOpen(!ArmOverlay_IsOpen());
            return;
        case ARMORINES_HK_FAST_FORWARD: {
            const bool ff = !g_fast_forward.load();
            g_fast_forward.store(ff);
            const uint32_t mult = ff ? static_cast<uint32_t>(std::max(2.0f, g_settings.fast_forward_speed)) : 1u;
            ultramodern::set_speed_multiplier(mult);
            snprintf(g_status_msg, sizeof(g_status_msg), ff ? "Fast-forward ON (%ux)" : "Fast-forward OFF (1x)", mult);
            return;
        }
        case ARMORINES_HK_BUG_REPORT:
            if (ArmOverlay_IsBugReportOpen()) {
                ArmOverlay_SetOpen(false);
            } else if (ArmOverlay_IsOpen()) {
                request_deferred_bug_capture();
            } else {
                capture_bug_report_now(nullptr, nullptr, 0);
            }
            return;
        case ARMORINES_HK_QUICKSAVE:
            ArmSaveState_RequestSave(0);
            snprintf(g_status_msg, sizeof(g_status_msg), "%s", "Quicksave requested (F5)...");
            return;
        case ARMORINES_HK_QUICKLOAD:
            ArmSaveState_RequestLoad(0);
            snprintf(g_status_msg, sizeof(g_status_msg), "%s", "Quickload requested (F9)...");
            return;
        case ARMORINES_HK_TOGGLE_FULLSCREEN:
            g_settings.video.display_mode = (g_settings.video.display_mode == 0) ? 1 : 0;
            apply_window_video_mode();
            ArmRenderer_SetVideoSettings(&g_settings.video);
            sync_ultramodern_gfx_config();
            ultramodern::trigger_config_action();
            port_settings_save(g_settings_path.c_str(), &g_settings);
            return;
        case ARMORINES_HK_PAUSE_MUTE:
            g_settings.audio.mute = !g_settings.audio.mute;
            ArmAudio_SetControls(g_settings.audio.master_volume, g_settings.audio.mute);
            port_settings_save(g_settings_path.c_str(), &g_settings);
            return;
        case ARMORINES_HK_EXIT: {
            SDL_Event qev{};
            qev.type = SDL_QUIT;
            SDL_PushEvent(&qev);
            return;
        }
        default:
            break;
        }
    }

    const int sc = static_cast<int>(kev.keysym.scancode);
    ArmControls_SetKeyScancode(sc, down);
    if (down && !ArmOverlay_IsOpen()) {
        ArmControls_FeedIntroKey(sc, kev.repeat != 0);
    }

    switch (kev.keysym.sym) {
    case SDLK_w:      ArmControls_SetKeyboardBit(ARMORINES_KB_STICK_UP, down); break;
    case SDLK_s:      ArmControls_SetKeyboardBit(ARMORINES_KB_STICK_DOWN, down); break;
    case SDLK_a:      ArmControls_SetKeyboardBit(ARMORINES_KB_STICK_LEFT, down); break;
    case SDLK_d:      ArmControls_SetKeyboardBit(ARMORINES_KB_STICK_RIGHT, down); break;
    case SDLK_SPACE:  ArmControls_SetKeyboardBit(ARMORINES_KB_A, down); break;
    case SDLK_f:      ArmControls_SetKeyboardBit(ARMORINES_KB_B, down); break;
    case SDLK_z:      ArmControls_SetKeyboardBit(ARMORINES_KB_Z, down); break;
    case SDLK_r:      ArmControls_SetKeyboardBit(ARMORINES_KB_R, down); break;
    case SDLK_q:      ArmControls_SetKeyboardBit(ARMORINES_KB_L, down); break;
    case SDLK_RETURN:
    case SDLK_KP_ENTER: ArmControls_SetKeyboardBit(ARMORINES_KB_START, down); break;
    case SDLK_UP:     ArmControls_SetKeyboardBit(ARMORINES_KB_DPAD_UP, down); break;
    case SDLK_DOWN:   ArmControls_SetKeyboardBit(ARMORINES_KB_DPAD_DOWN, down); break;
    case SDLK_LEFT:   ArmControls_SetKeyboardBit(ARMORINES_KB_DPAD_LEFT, down); break;
    case SDLK_RIGHT:  ArmControls_SetKeyboardBit(ARMORINES_KB_DPAD_RIGHT, down); break;
    case SDLK_i:      ArmControls_SetKeyboardBit(ARMORINES_KB_C_UP, down); break;
    case SDLK_k:      ArmControls_SetKeyboardBit(ARMORINES_KB_C_DOWN, down); break;
    case SDLK_j:      ArmControls_SetKeyboardBit(ARMORINES_KB_C_LEFT, down); break;
    case SDLK_l:      ArmControls_SetKeyboardBit(ARMORINES_KB_C_RIGHT, down); break;
    default: break;
    }
}
static void arm_shutdown_all(void) {
    printf("[Smoke] vi=%llu dl=%llu frames=%llu fb=0x%08X audio_calls=%llu queued=%llu rms=%.2f api=%s ss=%d/%d bug=%d\n",
           static_cast<unsigned long long>(g_vi_count.load()),
           static_cast<unsigned long long>(ArmRenderer_GetDlCount()),
           static_cast<unsigned long long>(ArmRenderer_GetFrameCount()),
           ArmRenderer_GetScreenFb(),
           static_cast<unsigned long long>(ArmAudio_GetCallCount()),
           static_cast<unsigned long long>(ArmAudio_GetTotalFramesQueued()),
           ArmAudio_GetRecentRms(),
           ArmRenderer_GetChosenApiName(),
           g_ss_saved ? 1 : 0,
           g_ss_loaded ? 1 : 0,
           g_bug_saved ? 1 : 0);
    fflush(stdout);

    ArmCursor_Shutdown();
    ArmOverlay_Shutdown();
    ArmControls_Shutdown();
    ArmAudio_Shutdown();
    if (g_window) {
        SDL_DestroyWindow(g_window);
        g_window = nullptr;
    }
    SDL_Quit();
#ifdef _WIN32
    timeEndPeriod(1);
#endif
}

static void arm_update_gfx(void *) {
    static uint32_t s_next_shot_mask = 0;
    static bool s_did_ss_save_req = false;
    static bool s_did_ss_load_req = false;
    static bool s_did_bug_req = false;
    static bool s_exiting = false;
    static auto s_last_tick = std::chrono::steady_clock::now();

    if (s_exiting) {
        return;
    }

    if (!g_game_started_called.exchange(true, std::memory_order_acq_rel)) {
        g_boot_time = std::chrono::steady_clock::now();
        recomp::start_game(u8"NARE", "");
        return;
    }

    const auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - s_last_tick).count() < 8) {
        return;
    }
    s_last_tick = now;

    bool quit_requested = false;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            quit_requested = true;
            break;
        }
        if (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_CLOSE) {
            if (ArmOverlay_IsOverlayWindowId(ev.window.windowID)) {
                ArmOverlay_SetOpen(false);
            } else {
                quit_requested = true;
                break;
            }
        } else if (ev.type == SDL_WINDOWEVENT &&
                   (ev.window.event == SDL_WINDOWEVENT_ENTER || ev.window.event == SDL_WINDOWEVENT_FOCUS_GAINED ||
                    ev.window.event == SDL_WINDOWEVENT_SHOWN || ev.window.event == SDL_WINDOWEVENT_RESIZED)) {
            ArmCursor_Reapply();
        }
        if (ev.type == SDL_CONTROLLERDEVICEADDED || ev.type == SDL_CONTROLLERDEVICEREMOVED) {
            ArmOverlay_ProcessSdlEvent(&ev);
        }
        if (ArmOverlay_IsOpen() &&
            (ArmOverlay_IsOverlayWindowId(ev.window.windowID) ||
             ev.type == SDL_CONTROLLERDEVICEADDED || ev.type == SDL_CONTROLLERDEVICEREMOVED)) {
            ArmOverlay_ProcessSdlEvent(&ev);
            if (ev.type == SDL_KEYDOWN &&
                (ev.key.keysym.scancode == SDL_SCANCODE_F1 || ev.key.keysym.sym == SDLK_F1) &&
                ev.key.repeat == 0) {
                ArmOverlay_SetOpen(false);
            }
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            handle_sdl_key_event(ev.key, true);
        } else if (ev.type == SDL_KEYUP) {
            handle_sdl_key_event(ev.key, false);
        } else if (ev.type == SDL_CONTROLLERBUTTONDOWN || ev.type == SDL_JOYBUTTONDOWN ||
                   (ev.type == SDL_CONTROLLERAXISMOTION && std::abs(ev.caxis.value) > 12000) ||
                   (ev.type == SDL_JOYAXISMOTION && std::abs(ev.jaxis.value) > 16000)) {
            int inst_id = -1;
            if (ev.type == SDL_CONTROLLERBUTTONDOWN) inst_id = ev.cbutton.which;
            else if (ev.type == SDL_JOYBUTTONDOWN) inst_id = ev.jbutton.which;
            else if (ev.type == SDL_CONTROLLERAXISMOTION) inst_id = ev.caxis.which;
            else if (ev.type == SDL_JOYAXISMOTION) inst_id = ev.jaxis.which;
            if (inst_id >= 0) {
                ArmControls_PromoteControllerByInstanceId(inst_id);
            }
            if (!ArmOverlay_IsOpen() && !ArmControls_IsCapturing(nullptr)) {
                ArmControls_NoteControllerActivity();
                ArmCursor_HideImmediate();
            }
        } else if (ev.type == SDL_MOUSEMOTION) {
            if (std::abs(ev.motion.xrel) > 1 || std::abs(ev.motion.yrel) > 1) {
                ArmCursor_NoteActivity();
            }
            int ww = 1280, wh_px = 720;
            SDL_GetWindowSize(g_window, &ww, &wh_px);
            ArmControls_FeedMousePosition(static_cast<float>(ev.motion.x), static_cast<float>(ev.motion.y), ww, wh_px);
            const float nx = (ww > 0) ? (static_cast<float>(ev.motion.x) / static_cast<float>(ww)) : 0.5f;
            const float ny = (wh_px > 0) ? (static_cast<float>(ev.motion.y) / static_cast<float>(wh_px)) : 0.5f;
            ArmControls_FeedMouseMotion(static_cast<float>(ev.motion.xrel), static_cast<float>(ev.motion.yrel), nx, ny);
        } else if (ev.type == SDL_MOUSEBUTTONDOWN || ev.type == SDL_MOUSEBUTTONUP) {
            ArmCursor_NoteActivity();
            int ww = 1280, wh_px = 720;
            SDL_GetWindowSize(g_window, &ww, &wh_px);
            ArmControls_FeedMousePosition(static_cast<float>(ev.button.x), static_cast<float>(ev.button.y), ww, wh_px);
            ArmControls_FeedMouseButton(static_cast<int>(ev.button.button), ev.type == SDL_MOUSEBUTTONDOWN);
        } else if (ev.type == SDL_MOUSEWHEEL) {
            ArmCursor_NoteActivity();
            ArmControls_FeedMouseWheel(ev.wheel.y);
        }
    }

    if (!ArmControls_IsCapturing(nullptr) && ArmControls_CheckQuickMenuChord()) {
        ArmOverlay_SetOpen(!ArmOverlay_IsOpen());
    }

    uint8_t *rdram = g_rdram_ptr.load(std::memory_order_acquire);
    static bool s_prev_ovl_open = false;
    static uint32_t s_pad_absorb_until_ms = 0;
    const bool ovl_open = ArmOverlay_IsOpen();
    if (s_prev_ovl_open && !ovl_open) {
        s_pad_absorb_until_ms = SDL_GetTicks() + 240u;
    }
    s_prev_ovl_open = ovl_open;
    const bool absorb_pad = ovl_open || (s_pad_absorb_until_ms != 0u && (int32_t)(s_pad_absorb_until_ms - SDL_GetTicks()) > 0);
    ArmControls_SetOverlayOpen(absorb_pad);
    ArmInputBridge_SetRuntimeState(rdram, g_settings.video.widescreen, absorb_pad);
    ArmCursor_SetControlProfile(ArmControls_GetEffectiveProfile(&g_settings.controls));
    ArmCursor_SetUiActive(ovl_open);
    ArmCursor_Update();

    g_ss_saved = ArmSaveState_HasSaved();
    g_ss_loaded = ArmSaveState_HasLoaded();

    {
        static bool s_game_paused = false;
        const bool want_paused = ovl_open && g_settings.pause_while_open && (g_smoke_seconds <= 0);
        if (want_paused != s_game_paused) {
            s_game_paused = want_paused;
            ultramodern::set_paused(want_paused);
            ArmAudio_SetPaused(want_paused);
        }
    }

    if (ovl_open) {
        const ArmOverlayStats stats = make_overlay_stats();
        const unsigned flags = ArmOverlay_Render(
            &g_settings, &stats, g_settings_path.c_str(), g_reports_dir.c_str(),
            g_status_msg, sizeof(g_status_msg));
        if (flags & ARMORINES_OVL_FLAG_APPLY_VIDEO) {
            apply_window_video_mode();
            ArmRenderer_SetVideoSettings(&g_settings.video);
            sync_ultramodern_gfx_config();
            ultramodern::trigger_config_action();
        }
        if (flags & ARMORINES_OVL_FLAG_APPLY_AUDIO) {
            ArmAudio_SetControls(g_settings.audio.master_volume, g_settings.audio.mute);
        }
        if (flags & ARMORINES_OVL_FLAG_SETTINGS_DIRTY) {
            ArmInputBridge_SetConfig(&g_settings.controls);
            port_settings_save(g_settings_path.c_str(), &g_settings);
        }
        if (flags & ARMORINES_OVL_FLAG_QUICKSAVE_REQ) ArmSaveState_RequestSave(0);
        if (flags & ARMORINES_OVL_FLAG_QUICKLOAD_REQ) ArmSaveState_RequestLoad(0);
        if (flags & ARMORINES_OVL_FLAG_BUG_REPORT_REQ) request_deferred_bug_capture();
        if (flags & ARMORINES_OVL_FLAG_RESET_PORT) {
            g_reset_requested.store(true);
            quit_requested = true;
            ArmOverlay_SetOpen(false);
        }
        if (flags & ARMORINES_OVL_FLAG_QUIT_PORT) {
            g_reset_requested.store(false);
            quit_requested = true;
            ArmOverlay_SetOpen(false);
        }
    }

    if (g_pending_bug_capture) {
        const uint64_t cur_frame = ArmRenderer_GetFrameCount();
        const uint32_t cur_ms = SDL_GetTicks();
        if (cur_frame > g_pending_bug_start_frame || (cur_ms - g_pending_bug_start_ms) >= 350u) {
            g_pending_bug_capture = false;
            capture_bug_report_now(nullptr, nullptr, 0);
        }
    }

    const auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now - g_boot_time).count();
    const int elapsed_s = static_cast<int>(elapsed_ms / 1000);

    if (g_smoke_auto_input) {
        const bool pulse_start = (elapsed_ms >= 3500 && elapsed_ms < 3700) ||
                                 (elapsed_ms >= 6500 && elapsed_ms < 6700) ||
                                 (elapsed_ms >= 9500 && elapsed_ms < 9700) ||
                                 (elapsed_ms >= 12000 && elapsed_ms < 12200);
        const bool pulse_a = (elapsed_ms >= 5000 && elapsed_ms < 5200) ||
                             (elapsed_ms >= 8000 && elapsed_ms < 8200) ||
                             (elapsed_ms >= 10800 && elapsed_ms < 11000);
        ArmControls_SetKeyboardBit(ARMORINES_KB_START, pulse_start);
        ArmControls_SetKeyboardBit(ARMORINES_KB_A, pulse_a);
    }

    if (!g_smoke_shots_dir.empty()) {
        const int shot_marks[5] = {4, 8, 12, 16, 19};
        for (int m = 0; m < 5; m++) {
            if (elapsed_s >= shot_marks[m] && (s_next_shot_mask & (1u << m)) == 0u) {
                s_next_shot_mask |= (1u << m);
                save_smoke_shot(g_smoke_shots_dir, shot_marks[m]);
            }
        }
    }

    if (g_test_savestate && rdram) {
        if (!s_did_ss_save_req && elapsed_ms >= 13500) {
            s_did_ss_save_req = true;
            ArmSaveState_RequestSave(0);
        }
        if (s_did_ss_save_req && !g_ss_saved && ArmSaveState_HasSaved()) {
            g_ss_saved = true;
        }
        if (s_did_ss_save_req && !g_ss_saved && elapsed_ms >= 14800) {
            g_ss_saved = ArmSaveState_QuickSaveNow(rdram, 0);
        }
        if (g_ss_saved && !s_did_ss_load_req && elapsed_ms >= 15200) {
            s_did_ss_load_req = true;
            ArmSaveState_RequestLoad(0);
        }
        if (s_did_ss_load_req && !g_ss_loaded && ArmSaveState_HasLoaded()) {
            g_ss_loaded = true;
        }
        if (s_did_ss_load_req && !g_ss_loaded && elapsed_ms >= 16600) {
            g_ss_loaded = ArmSaveState_QuickLoadNow(rdram, 0, 0u);
        }
    }

    if (g_test_bug_report && !s_did_bug_req && elapsed_ms >= 17500) {
        s_did_bug_req = true;
        char zip_out[768] = "";
        capture_bug_report_now("Autonomous smoke verification bundle", zip_out, sizeof(zip_out));
    }

    if (quit_requested || (g_smoke_seconds > 0 && elapsed_s >= g_smoke_seconds)) {
        s_exiting = true;
        ultramodern::set_paused(false);
        ArmAudio_SetPaused(false);
        arm_shutdown_all();
        ultramodern::quit();
        if (g_smoke_seconds > 0) {
            std::_Exit(0);
        }
    }
}
} // namespace

int main(int argc, char **argv) {
#ifdef _WIN32
    enable_per_monitor_dpi_awareness();
    AddVectoredExceptionHandler(1, arm_veh_handler);
    timeBeginPeriod(1);
#endif

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--rom") == 0 && i + 1 < argc) {
            g_cli_rom_override = argv[++i];
        } else if (strcmp(argv[i], "--smoke-seconds") == 0 && i + 1 < argc) {
            g_smoke_seconds = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--smoke-auto-input") == 0) {
            g_smoke_auto_input = true;
        } else if (strcmp(argv[i], "--smoke-shots-dir") == 0 && i + 1 < argc) {
            g_smoke_shots_dir = argv[++i];
        } else if (strcmp(argv[i], "--test-savestate") == 0) {
            g_test_savestate = true;
        } else if (strcmp(argv[i], "--test-bug-report") == 0) {
            g_test_bug_report = true;
        } else if (strcmp(argv[i], "--backend") == 0 && i + 1 < argc) {
            g_cli_backend_override = argv[++i];
        } else if (strcmp(argv[i], "--headless") == 0) {
            g_headless = true;
        }
    }

    resolve_userdata_paths(argv[0]);

    port_settings_load(g_settings_path.c_str(), &g_settings);
    if (!g_cli_backend_override.empty()) {
        snprintf(g_settings.video.graphics_api, sizeof(g_settings.video.graphics_api), "%s", g_cli_backend_override.c_str());
    }
    if (!g_cli_rom_override.empty()) {
        snprintf(g_settings.rom_path, sizeof(g_settings.rom_path), "%s", g_cli_rom_override.c_str());
    }

    const std::string rom_path = find_default_rom(argv[0]);
    if (rom_path.empty()) {
        fprintf(stderr, "[Boot] Could not find Armorines US ROM (.z64). Pass --rom <path> or set rom_path in settings.json.\n");
        return 1;
    }

    std::vector<uint8_t> rom_bytes;
    if (!load_file_bytes(rom_path, rom_bytes)) {
        fprintf(stderr, "[Boot] Failed to read ROM: %s\n", rom_path.c_str());
        return 1;
    }
    normalize_rom_to_z64(rom_bytes);
    if (rom_bytes.size() >= 0x40u) {
        char code[5] = {
            static_cast<char>(rom_bytes[0x3B]),
            static_cast<char>(rom_bytes[0x3C]),
            static_cast<char>(rom_bytes[0x3D]),
            static_cast<char>(rom_bytes[0x3E]),
            '\0'
        };
        g_rom_id = code;

        char title[21]{};
        memcpy(title, rom_bytes.data() + 0x20, 20);
        for (int i = 19; i >= 0 && (title[i] == ' ' || title[i] == '\0'); i--) {
            title[i] = '\0';
        }
        if (title[0]) {
            g_rom_title = title;
        }
    }
    const uint64_t rom_hash = XXH3_64bits(rom_bytes.data(), rom_bytes.size());
    fprintf(stderr, "[ROM] Loaded read-only '%s' in-memory as .z64 (%zu MB, ID=%s, Title=%s, XXH3=0x%016llX)\n",
            rom_path.c_str(), rom_bytes.size() / (1024u * 1024u), g_rom_id.c_str(), g_rom_title.c_str(),
            static_cast<unsigned long long>(rom_hash));

    SDL_SetHint(SDL_HINT_VIDEO_MINIMIZE_ON_FOCUS_LOSS, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
    SDL_SetHint("SDL_GAMECONTROLLER_ALLOW_STEAM_VIRTUAL_GAMEPAD", "1");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_HAPTIC) != 0) {
        fprintf(stderr, "[SDL] SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    int desk_w = 1280, desk_h = 720;
    resolve_desktop_display_mode(0, &desk_w, &desk_h);
    const int init_h = (g_settings.video.display_mode >= 1) ? desk_h
                       : (g_settings.video.height > 0) ? g_settings.video.height
                       : (240 * std::clamp(g_settings.video.internal_scale, 1, 4));
    const int init_w = (g_settings.video.display_mode >= 1) ? desk_w
                       : (g_settings.video.width > 0) ? g_settings.video.width
                       : compute_window_w(g_settings.video.internal_scale, g_settings.video.widescreen);
    uint32_t win_flags = SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
    if (g_headless || g_smoke_seconds > 0) {
        if (g_headless) win_flags |= SDL_WINDOW_HIDDEN;
    } else if (g_settings.video.display_mode >= 1) {
        win_flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    }

    g_window = SDL_CreateWindow(
        "Armorines: Project S.W.A.R.M. (PC Port)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        init_w,
        init_h,
        win_flags);
    if (!g_window) {
        fprintf(stderr, "[SDL] SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    ultramodern::renderer::WindowHandle wh{};
#ifdef _WIN32
    SDL_SysWMinfo wm{};
    SDL_VERSION(&wm.version);
    if (SDL_GetWindowWMInfo(g_window, &wm)) {
        wh.window = wm.info.win.window;
    }
    wh.thread_id = GetCurrentThreadId();
#else
    wh.window = g_window;
#endif

    ArmRenderer_SetDataDir(g_rt64_dir.c_str());
    ArmRenderer_SetVideoSettings(&g_settings.video);
    sync_ultramodern_gfx_config();
    ArmAudio_SetControls(g_settings.audio.master_volume, g_settings.audio.mute);
    ArmControls_Init();
    ArmInputBridge_SetConfig(&g_settings.controls);
    ArmSaveState_Init(g_savestate_dir.c_str());
    ArmBugReport_Init(g_reports_dir.c_str(), g_settings_path.c_str());
    ArmOverlay_Init();
    ArmOverlay_SetMainWindow(g_window);
    ArmCursor_Init(g_window);

    recomp::register_config_path(g_memcard_dir);
    armorines_overlays_register();

    recomp::GameEntry entry{};
    entry.rom_hash = rom_hash;
    entry.internal_name = g_rom_title;
    entry.display_name = "Armorines: Project S.W.A.R.M.";
    entry.game_id = u8"NARE";
    entry.mod_game_id = "armorines-swarm";
    entry.save_type = recomp::SaveType::AllowAll;
    entry.is_enabled = true;
    entry.has_compressed_code = false;
    entry.entrypoint_address = static_cast<gpr>(static_cast<int32_t>(0x80000400u));
    entry.entrypoint = recomp_entrypoint;
    entry.thread_create_callback = on_thread_create;
    entry.on_init_callback = on_game_init;

    recomp::register_game(entry);
    recomp::set_rom_contents(std::move(rom_bytes));

    recomp::Configuration cfg{};
    cfg.argc = argc;
    cfg.argv = argv;
    cfg.project_version = recomp::Version(1, 0, 0);
    cfg.window_handle = wh;
    cfg.rsp_callbacks = make_rsp_callbacks();
    cfg.renderer_callbacks = armorines_get_renderer_callbacks();
    cfg.audio_callbacks = armorines_get_audio_callbacks();
    cfg.input_callbacks = armorines_get_input_callbacks();
    cfg.gfx_callbacks = make_gfx_callbacks(wh);
    cfg.events_callbacks = make_events_callbacks();
    cfg.error_handling_callbacks = make_error_callbacks();
    cfg.threads_callbacks = make_thread_callbacks();

    recomp::start(cfg);
#ifdef _WIN32
    timeEndPeriod(1);
#endif
    if (g_reset_requested.load() && g_smoke_seconds <= 0) {
#ifdef _WIN32
        wchar_t exe_path[MAX_PATH] = {};
        if (GetModuleFileNameW(nullptr, exe_path, MAX_PATH) > 0) {
            STARTUPINFOW si{};
            PROCESS_INFORMATION pi{};
            si.cb = sizeof(si);
            std::wstring cmd_copy = GetCommandLineW();
            if (CreateProcessW(exe_path, cmd_copy.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
                WaitForSingleObject(pi.hProcess, INFINITE);
                DWORD exit_code = 0;
                GetExitCodeProcess(pi.hProcess, &exit_code);
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
                return static_cast<int>(exit_code);
            }
        }
#else
        execvp(argv[0], argv);
#endif
    }
    return 0;
}
