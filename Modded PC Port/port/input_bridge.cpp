#include "port/controls.h"
#include "port/menu_mouse.h"
#include "ultramodern/ultramodern.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>

extern "C" {
void armorines_host_set_control_config(int profile, float twin_sens, float mouse_sens, int invert_x, int invert_y);
}

namespace {
std::mutex g_cfg_mutex;
ArmControlConfig g_cfg{};
bool g_cfg_init = false;
std::atomic<uint8_t *> g_runtime_rdram{nullptr};
std::atomic<bool> g_overlay_open{false};

static void sync_host_controls(const ArmControlConfig &cfg) {
    armorines_host_set_control_config(
        static_cast<int>(ArmControls_GetEffectiveProfile(&cfg)),
        cfg.twin_stick_sensitivity,
        cfg.mouse_sensitivity,
        cfg.invert_look_x ? 1 : 0,
        cfg.invert_look_y ? 1 : 0);
}

static void ensure_cfg_init(void) {
    if (!g_cfg_init) {
        ArmControls_InitDefaultConfig(&g_cfg);
        g_cfg_init = true;
        sync_host_controls(g_cfg);
    }
}

static void arm_poll_input(void) {
    ArmControlConfig local_cfg{};
    {
        std::lock_guard<std::mutex> lock(g_cfg_mutex);
        ensure_cfg_init();
        local_cfg = g_cfg;
    }

    uint8_t *rdram = g_runtime_rdram.load(std::memory_order_acquire);
    const bool in_menu = rdram ? ArmMenuMouse_DetectMenuMode(rdram) : true;
    ArmControls_SetMenuMode(in_menu);
    ArmControls_SetFpsGameplay(rdram ? ArmMenuMouse_IsFpsGameplay(rdram) : false);
    ArmControls_Poll(&local_cfg);
    sync_host_controls(local_cfg);
}

static bool arm_get_input(int controller_num, uint16_t *buttons, float *x, float *y) {
    if (controller_num < 0 || controller_num >= ARMORINES_MAX_PADS) {
        return false;
    }
    if (g_overlay_open.load(std::memory_order_acquire)) {
        if (buttons) *buttons = 0;
        if (x) *x = 0.0f;
        if (y) *y = 0.0f;
        return (controller_num == 0);
    }

    ArmN64Pad pad{};
    ArmControls_GetN64Pad(controller_num, &pad);
    if (pad.errnum != 0) {
        return false;
    }

    if (buttons) *buttons = pad.buttons;
    if (x) *x = std::clamp(static_cast<float>(pad.stick_x) / static_cast<float>(ARMORINES_N64_STICK_MAX), -1.0f, 1.0f);
    if (y) *y = std::clamp(static_cast<float>(pad.stick_y) / static_cast<float>(ARMORINES_N64_STICK_MAX), -1.0f, 1.0f);
    return true;
}

static void arm_set_rumble(int controller_num, bool rumble) {
    bool enabled = true;
    {
        std::lock_guard<std::mutex> lock(g_cfg_mutex);
        ensure_cfg_init();
        enabled = g_cfg.rumble_enabled;
    }
    const bool active = (rumble && enabled);
    const float amp = active ? 0.75f : 0.0f;
    ArmControls_SetRumble(controller_num, amp, amp, active ? 500u : 0u);
}

static ultramodern::input::connected_device_info_t arm_get_connected_device_info(int controller_num) {
    ultramodern::input::connected_device_info_t info{};
    if (controller_num == 0) {
        info.connected_device = ultramodern::input::Device::Controller;
        info.connected_pak = ultramodern::input::Pak::ControllerAndRumblePak;
        return info;
    }
    if (controller_num > 0 && controller_num < ARMORINES_MAX_PADS) {
        ArmN64Pad pad{};
        ArmControls_GetN64Pad(controller_num, &pad);
        if (pad.errnum == 0) {
            info.connected_device = ultramodern::input::Device::Controller;
            info.connected_pak = ultramodern::input::Pak::ControllerAndRumblePak;
            return info;
        }
    }
    info.connected_device = ultramodern::input::Device::None;
    info.connected_pak = ultramodern::input::Pak::None;
    return info;
}
} // namespace

void ArmInputBridge_SetConfig(const ArmControlConfig *cfg) {
    if (!cfg) return;
    std::lock_guard<std::mutex> lock(g_cfg_mutex);
    g_cfg = *cfg;
    g_cfg_init = true;
    sync_host_controls(g_cfg);
}

void ArmInputBridge_SetRuntimeState(uint8_t *rdram, bool widescreen, bool overlay_open) {
    (void)widescreen;
    g_runtime_rdram.store(rdram, std::memory_order_release);
    g_overlay_open.store(overlay_open, std::memory_order_release);
    ArmMenuMouse_SetOverlayOpen(overlay_open);
}

ultramodern::input::callbacks_t armorines_get_input_callbacks(void) {
    ultramodern::input::callbacks_t cb{};
    cb.poll_input = arm_poll_input;
    cb.get_input = arm_get_input;
    cb.set_rumble = arm_set_rumble;
    cb.get_connected_device_info = arm_get_connected_device_info;
    return cb;
}
