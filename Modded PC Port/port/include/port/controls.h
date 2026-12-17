#ifndef ARMORINES_PORT_CONTROLS_H
#define ARMORINES_PORT_CONTROLS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ARMORINES_MAX_PADS 4
#define ARMORINES_N64_STICK_MAX 80

typedef enum ArmControlProfile {
    ARMORINES_PROFILE_CLASSIC = 0,
    ARMORINES_PROFILE_RETRO_N64 = 0,
    ARMORINES_PROFILE_MODERN = 1,
    ARMORINES_PROFILE_MODERN_TWIN_STICK = 1,
    ARMORINES_PROFILE_MKB = 2,
    ARMORINES_PROFILE_MOUSE_KEYBOARD = 2,
    ARMORINES_PROFILE_CUSTOM = 3,
    ARMORINES_PROFILE_COUNT = 4
} ArmControlProfile;

typedef enum ArmInputDevice {
    ARMORINES_INPUT_DEVICE_CONTROLLER = 0,
    ARMORINES_INPUT_DEVICE_MKB = 1
} ArmInputDevice;

/* N64 controller button bitmask (big-endian N64 order mapped to host u16). */
enum {
    ARMORINES_N64_C_RIGHT    = 0x0001u,
    ARMORINES_N64_C_LEFT     = 0x0002u,
    ARMORINES_N64_C_DOWN     = 0x0004u,
    ARMORINES_N64_C_UP       = 0x0008u,
    ARMORINES_N64_R          = 0x0010u,
    ARMORINES_N64_L          = 0x0020u,
    ARMORINES_N64_DPAD_RIGHT = 0x0100u,
    ARMORINES_N64_DPAD_LEFT  = 0x0200u,
    ARMORINES_N64_DPAD_DOWN  = 0x0400u,
    ARMORINES_N64_DPAD_UP    = 0x0800u,
    ARMORINES_N64_START      = 0x1000u,
    ARMORINES_N64_Z          = 0x2000u,
    ARMORINES_N64_B          = 0x4000u,
    ARMORINES_N64_A          = 0x8000u
};

/* Logical actions fed from keyboard or custom bindings. */
typedef enum ArmKeyAction {
    ARMORINES_KB_STICK_UP = 0,
    ARMORINES_KB_STICK_DOWN,
    ARMORINES_KB_STICK_LEFT,
    ARMORINES_KB_STICK_RIGHT,
    ARMORINES_KB_A,
    ARMORINES_KB_B,
    ARMORINES_KB_C_UP,
    ARMORINES_KB_C_DOWN,
    ARMORINES_KB_C_LEFT,
    ARMORINES_KB_C_RIGHT,
    ARMORINES_KB_Z,
    ARMORINES_KB_R,
    ARMORINES_KB_L,
    ARMORINES_KB_START,
    ARMORINES_KB_DPAD_UP,
    ARMORINES_KB_DPAD_DOWN,
    ARMORINES_KB_DPAD_LEFT,
    ARMORINES_KB_DPAD_RIGHT,
    ARMORINES_KB_COUNT
} ArmKeyAction;

typedef enum ArmBindSourceType {
    ARMORINES_BIND_NONE = 0,
    ARMORINES_BIND_GC_BUTTON,
    ARMORINES_BIND_GC_AXIS,
    ARMORINES_BIND_JOY_BUTTON,
    ARMORINES_BIND_JOY_AXIS,
    ARMORINES_BIND_JOY_HAT,
    ARMORINES_BIND_KEY
} ArmBindSourceType;

typedef struct ArmCustomBinding {
    uint8_t source_type; /* ArmBindSourceType */
    int16_t index;       /* SDL_GameControllerButton/Axis, joy index, or SDL_Scancode */
    int8_t  direction;   /* Axis direction (-1/+1) or HAT bitmask */
} ArmCustomBinding;

typedef struct ArmRawControllerSnapshot {
    uint8_t gc_buttons[24];
    float   gc_axes[8];
    uint8_t joy_buttons[32];
    float   joy_axes[16];
    uint8_t joy_hats[4];
    uint8_t key_down[512];
} ArmRawControllerSnapshot;

typedef struct ArmControlConfig {
    char  profile_name[64];
    bool  classic_controls;
    bool  custom_controls;
    char  input_api[16];
    bool  swap_z_and_l;
    bool  swap_left_stick_and_dpad;
    float stick_deadzone;
    float c_stick_threshold;
    float trigger_threshold;
    float dpad_axis_threshold;
    float twin_stick_sensitivity;
    float mouse_sensitivity;
    bool  invert_look_x;
    bool  invert_look_y;
    bool  rumble_enabled;
    ArmCustomBinding custom_bindings[ARMORINES_KB_COUNT];
} ArmControlConfig;

typedef struct ArmXboxInput {
    float lx, ly;
    float rx, ry;
    float lt, rt;
    bool  a, b, x, y;
    bool  lb, rb;
    bool  back_select, start;
    bool  dpad_up, dpad_down, dpad_left, dpad_right;
} ArmXboxInput;

typedef struct ArmN64Pad {
    uint16_t buttons;
    int8_t   stick_x;
    int8_t   stick_y;
    uint8_t  errnum;
} ArmN64Pad;

typedef struct ArmModernInputState {
    float move_x;
    float move_y;
    float right_stick_x;
    float right_stick_y;
    float look_dx;
    float look_dy;
    bool  aim_held;
    bool  fire_held;
    bool  alt_fire_held;
    bool  jump_held;
    bool  crouch_held;
    bool  use_held;
    bool  reload_held;
    bool  pause_held;
    int   weapon_cycle_delta;
    int   gadget_cycle_delta;
    float mouse_dx;
    float mouse_dy;
    bool  mouse_lmb_held;
    bool  mouse_rmb_held;
    float mouse_norm_x;
    float mouse_norm_y;
    bool  switch_weapon_gadget_edge;
    bool  objectives_edge;
    bool  menu_accept_edge;
    bool  menu_back_edge;
    bool  menu_up_edge;
    bool  menu_down_edge;
    bool  menu_left_edge;
    bool  menu_right_edge;
    bool  menu_start_edge;
    bool  menu_subscreen_edge;
    bool  kb_open;
} ArmModernInputState;

void ArmControls_InitDefaultConfig(ArmControlConfig *cfg);
void ArmControls_InitDefaultCustomBindings(ArmCustomBinding bindings[ARMORINES_KB_COUNT]);
ArmControlProfile ArmControls_ParseProfile(const char *profile_name);
const char *ArmControls_ProfileDisplayName(ArmControlProfile profile);
void ArmControls_SetOverlayOpen(bool open);
void ArmControls_SetActiveInputDevice(ArmInputDevice device);
ArmInputDevice ArmControls_GetActiveInputDevice(void);
void ArmControls_NoteControllerActivity(void);
void ArmControls_NoteMkbActivity(void);
ArmControlProfile ArmControls_GetEffectiveProfile(const ArmControlConfig *cfg);
const char *ArmControls_ActiveModeDisplayName(const ArmControlConfig *cfg);
const char *ArmControls_GetN64ActionName(int kb_action);
const char *ArmControls_BindSourceTypeToStr(uint8_t source_type);
uint8_t ArmControls_ParseBindSourceType(const char *str);
void ArmControls_FormatBinding(const ArmCustomBinding *b, char *buf, int buf_size);

void ArmControls_MapXboxToN64(const ArmXboxInput *in,
                              const ArmControlConfig *cfg,
                              ArmN64Pad *out);
void ArmControls_MapCustomToN64(const ArmRawControllerSnapshot *raw,
                                const ArmControlConfig *cfg,
                                ArmN64Pad *out);
float ArmControls_ComputeEffectiveMouseSens(float base_sensitivity, bool aiming);

void ArmControls_Init(void);
void ArmControls_Shutdown(void);
void ArmControls_Poll(const ArmControlConfig *cfg);
void ArmControls_GetN64Pad(int port, ArmN64Pad *out);
void ArmControls_ConsumeModernInput(ArmModernInputState *out);
void ArmControls_PeekModernInput(ArmModernInputState *out);
void ArmControls_GetLastXboxInput(int port, ArmXboxInput *out);
bool ArmControls_HasAnyConnectedController(void);
bool ArmControls_CheckQuickMenuChord(void);
void ArmControls_PromoteControllerByInstanceId(int instance_id);
void ArmControls_SetKeyboardBit(int key_action, bool pressed);
void ArmControls_SetKeyScancode(int scancode, bool pressed);
void ArmControls_FeedMouseMotion(float dx, float dy, float norm_x, float norm_y);
void ArmControls_FeedMouseButton(int button, bool pressed);
void ArmControls_FeedMouseWheel(int wheel_y);
void ArmControls_SetRumble(int port, float low_freq, float high_freq, uint32_t duration_ms);
void ArmControls_GetControllerName(int port, char *buf, int buf_size);

void ArmControls_SetMenuMode(bool in_menu);
bool ArmControls_IsMenuMode(void);
void ArmControls_SetFpsGameplay(bool in_fps_gameplay);
bool ArmControls_IsFpsGameplay(void);

bool ArmControls_WindowToVirtualUI(float wx, float wy, int win_w, int win_h,
                                    float *out_vx, float *out_vy);
bool ArmControls_ShouldCaptureRelativeMouse(ArmControlProfile profile,
                                            bool overlay_open,
                                            bool window_focused,
                                            bool in_fps_gameplay,
                                            bool in_any_menu);
void ArmControls_FeedMousePosition(float wx, float wy, int win_w, int win_h);
void ArmControls_GetMousePosition(float *out_wx, float *out_wy,
                                  int *out_win_w, int *out_win_h,
                                  bool *out_has_pos);
void ArmControls_FlushMouseDelta(void);
void ArmControls_FeedIntroKey(int sdl_scancode, bool is_repeat);
bool ArmControls_ConsumeIntroSkipEdge(void);
void ArmControls_ConsumeMenuMouseEvents(bool *out_lmb_click,
                                        bool *out_rmb_click,
                                        bool *out_lmb_held,
                                        int *out_wheel_y);
void ArmControls_DiscardPendingMenuClicks(void);

void ArmControls_BeginCapture(int kb_action);
void ArmControls_CancelCapture(void);
bool ArmControls_IsCapturing(int *out_kb_action);
bool ArmControls_PollCapture(ArmControlConfig *cfg);

#ifdef __cplusplus
}
#endif

#endif /* ARMORINES_PORT_CONTROLS_H */
