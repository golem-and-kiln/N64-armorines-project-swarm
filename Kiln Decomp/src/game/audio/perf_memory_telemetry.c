/* Performance and memory telemetry overlay for polygon count, FPS statistics, and heap usage. */

#include "common.h"
#include "types/swarm_structs.h"
#include "types/swarm_sdk.h"
#include "types/swarm_globals.h"
#include "game_api.h"
#include "audio/perf_memory_telemetry.h"

/**
 * Computes floor(val) as a signed 32-bit integer without relying on libm floorf.
 */
static s32 AudioDebug_FloorToS32(f32 val) {
    s32 whole = (s32)val;

    if ((val < 0.0f) && ((f32)whole != val)) {
        whole -= 1;
    }
    return whole;
}

/**
 * Draws a single debug overlay text line and returns the Y coordinate for the next line.
 */
static s32 AudioDebug_DrawLine(char *text_buf, s32 pos_x, s32 cur_y, f32 scale) {
    Ai_Update_0004((s32)(uintptr_t)text_buf, pos_x, cur_y, AUDIO_DEBUG_ALPHA_OPAQUE, 0, 0, scale, scale);
    return cur_y + gAudioState_0017;
}

/**
 * Formats and draws an integer metric line using the given printf format string.
 */
static s32 AudioDebug_DrawIntLine(char *text_buf, const char *fmt, s32 value, s32 pos_x, s32 cur_y, f32 scale) {
    sprintf(text_buf, fmt, value);
    return AudioDebug_DrawLine(text_buf, pos_x, cur_y, scale);
}

/**
 * Formats a float into integer and two-digit fractional parts ("%d.%d") and draws it.
 */
static s32 AudioDebug_DrawFixedLine(char *text_buf, const char *fmt, f32 value, s32 pos_x, s32 cur_y, f32 scale) {
    s32 whole = AudioDebug_FloorToS32(value);
    f32 frac_scaled = (value - (f32)whole) * AUDIO_FIXED_FRAC_SCALE;
    s32 frac = AudioDebug_FloorToS32(frac_scaled);

    sprintf(text_buf, fmt, whole, frac);
    return AudioDebug_DrawLine(text_buf, pos_x, cur_y, scale);
}

s32 AudioMix_Update_0032(s32 pos_x, s32 pos_y, f32 scale) {
    char text_buf[AUDIO_DEBUG_TEXT_BUF_SIZE];
    void *perf_raw = kAudioTable_0008;
    AudioDebugPerfCounters *perf_stats = perf_raw;
    void *min_polys_raw = kAudioTable_0010;
    s32 *min_polys = min_polys_raw;
    void *max_polys_raw = kAudioTable_0011;
    s32 *max_polys = max_polys_raw;
    void *timing_raw = kCameraTable_0008;
    const AudioDebugFrameTiming *timing = timing_raw;
    AudioDebugRenderTarget *render_target = (AudioDebugRenderTarget *)(uintptr_t)gCoreState_0112;
    AudioDebugDisplayCmd *dl_head = (AudioDebugDisplayCmd *)(uintptr_t)render_target->dl_buffer_addr;
    s32 poly_count;
    s32 cur_y = pos_y;

    perf_stats->frame_counter += 1;
    poly_count = AudioMix_Update_0030(dl_head);

    if (poly_count < *min_polys) {
        *min_polys = poly_count;
    }
    if (*max_polys < poly_count) {
        *max_polys = poly_count;
    }

    cur_y = AudioDebug_DrawIntLine(text_buf, "   POLYS %d", poly_count, pos_x, cur_y, scale);
    cur_y = AudioDebug_DrawIntLine(text_buf, "MINPOLYS %d", *min_polys, pos_x, cur_y, scale);
    cur_y = AudioDebug_DrawIntLine(text_buf, "MAXPOLYS %d", *max_polys, pos_x, cur_y, scale);

    if (timing->frame_step != 0.0f) {
        void *fps_accum_raw = gAudioFloat_0009;
        AudioDebugFpsAccum *fps_accum = fps_accum_raw;
        void *sample_count_raw = kAudioTable_0007;
        s32 *sample_count = sample_count_raw;
        void *heap_raw = gCoreState_0038;
        const AudioDebugHeapBounds *heap = heap_raw;
        f32 frame_ms = gAudioFloat_0013;
        f32 fps;
        f32 avg_fps;
        f32 adjust_ticks;
        f32 adjusted_fps;
        u32 free_bytes = 0;
        u32 largest_free_bytes = 0;
        u32 total_bytes;

        if (frame_ms < gAudioFloat_0012) {
            frame_ms = gAudioFloat_0012;
        }
        if (frame_ms < 0.0f) {
            frame_ms = 0.0f;
        }

        fps = AUDIO_FPS_MS_PER_SECOND / frame_ms;
        fps_accum->fps_sum += fps;
        *sample_count += 1;

        if (*sample_count == AUDIO_FPS_WINDOW_RESET_AT) {
            *sample_count = AUDIO_FPS_WINDOW_HALF;
            fps_accum->max_fps = AUDIO_FPS_MAX_RESET;
            perf_stats->min_fps = AUDIO_FPS_MIN_RESET;
            fps_accum->fps_sum *= AUDIO_FPS_HALF_SCALE;
        }

        if (fps < perf_stats->min_fps) {
            perf_stats->min_fps = fps;
        }
        if (fps_accum->max_fps < fps) {
            fps_accum->max_fps = fps;
        }

        avg_fps = fps_accum->fps_sum / (f32)(*sample_count);
        adjust_ticks = gActorFloat_0050 * AUDIO_ADJUST_TICK_RATE;
        adjusted_fps = fps * (gActorFloat_0050 * AUDIO_ADJUST_TICK_RATE);

        cur_y = AudioDebug_DrawFixedLine(text_buf, "POSFPS   %d.%d", fps, pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawFixedLine(text_buf, "MINFPS   %d.%d", perf_stats->min_fps, pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawFixedLine(text_buf, "MAXFPS   %d.%d", fps_accum->max_fps, pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawFixedLine(text_buf, "AVEFPS   %d.%d", avg_fps, pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawFixedLine(text_buf, "ADJUST   %d.%d", adjust_ticks, pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawFixedLine(text_buf, "ADJFPS   %d.%d", adjusted_fps, pos_x, cur_y, scale);

        CoreTable_Get_0031(gCoreState_0038, &free_bytes, &largest_free_bytes);
        cur_y = AudioDebug_DrawIntLine(text_buf, "FREE  %d", (s32)(free_bytes >> AUDIO_BYTES_TO_KB_SHIFT), pos_x, cur_y, scale);
        cur_y = AudioDebug_DrawIntLine(text_buf, "LRGST %d", (s32)(largest_free_bytes >> AUDIO_BYTES_TO_KB_SHIFT), pos_x, cur_y, scale);

        total_bytes = heap->end_addr - heap->start_addr;
        cur_y = AudioDebug_DrawIntLine(text_buf, "TOTAL %d", (s32)(total_bytes >> AUDIO_BYTES_TO_KB_SHIFT), pos_x, cur_y, scale);
    }

    return cur_y;
}
