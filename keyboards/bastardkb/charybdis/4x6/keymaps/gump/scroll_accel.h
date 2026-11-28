#pragma once
#include <stdbool.h>
#include <stdint.h>

/*
 * Speed-based acceleration for drag-scroll.
 *
 * The pointing module turns ball movement into scroll steps of +-1, one step per fixed amount of movement, so the
 * time between steps measures how fast the ball is rolling. Steps closer together than SCROLL_ACCEL_SLOW_MS are
 * multiplied by SCROLL_ACCEL_SLOW_MS / gap (at most SCROLL_ACCEL_MAX): rolling twice as fast scrolls about twice as
 * far per step, so scrolling speeds up faster than the ball does. Slow rolls and direction changes stay 1:1.
 *
 * Override the two values in config.h to tune the feel.
 */
#ifndef SCROLL_ACCEL_SLOW_MS
#    define SCROLL_ACCEL_SLOW_MS 48
#endif
#ifndef SCROLL_ACCEL_MAX
#    define SCROLL_ACCEL_MAX 8
#endif

typedef struct {
    bool     started;
    int8_t   last_dir;
    uint32_t last_step_ms;
    bool     cached;
    uint32_t cached_ms;
    int8_t   cached_in;
    int8_t   cached_out;
} scroll_accel_t;

// Call once per axis per report. The pointing module also calls the user hook, so the same report can arrive twice in
// the same millisecond; the second call returns the first result instead of accelerating again.
static inline int8_t scroll_accel_apply(scroll_accel_t *s, int8_t in, uint32_t now) {
    if (in == 0) {
        return 0;
    }
    if (s->cached && s->cached_ms == now && (in == s->cached_in || in == s->cached_out)) {
        return s->cached_out;
    }

    const int8_t   dir  = in > 0 ? 1 : -1;
    const uint32_t gap  = now - s->last_step_ms;
    int32_t        mult = 1;
    if (s->started && dir == s->last_dir && gap < SCROLL_ACCEL_SLOW_MS) {
        mult = (int32_t)(SCROLL_ACCEL_SLOW_MS / (gap ? gap : 1));
        if (mult > SCROLL_ACCEL_MAX) {
            mult = SCROLL_ACCEL_MAX;
        }
    }

    int32_t out = (int32_t)in * mult;
    if (out > 127) {
        out = 127;
    } else if (out < -127) {
        out = -127;
    }

    s->started      = true;
    s->last_dir     = dir;
    s->last_step_ms = now;
    s->cached       = true;
    s->cached_ms    = now;
    s->cached_in    = in;
    s->cached_out   = (int8_t)out;
    return (int8_t)out;
}
