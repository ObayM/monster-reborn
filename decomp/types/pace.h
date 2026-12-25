/* Frame pacing: sleeps so the game runs at a fixed number of updates a second */
#pragma once
#include "std.h"

typedef struct Pace {
    uint32_t rate;              /* 0x00  updates a second, 0 for no limit */
    uint32_t period;            /* 0x04  milliseconds, 16.16 fixed point */
    uint32_t last;              /* 0x08  tick count of the last update */
    uint32_t part;              /* 0x0c  fraction carried to the next period */
    uint32_t slept;             /* 0x10 */
    uint32_t unknown_14;        /* 0x14 */
    uint32_t at[32];            /* 0x18  tick counts of recent frames */
    uint32_t waited[32];        /* 0x98 */
    uint32_t sample;            /* 0x118 */
    uint32_t frames;            /* 0x11c */
    uint8_t late;               /* 0x120 */
    uint32_t late_before;       /* 0x124  late frames in the last second */
    uint32_t lates;             /* 0x128 */
} Pace;
_Static_assert(sizeof(Pace) == 0x12c, "Pace");
_Static_assert(offsetof(Pace, waited) == 0x98, "Pace.waited");
_Static_assert(offsetof(Pace, late) == 0x120, "Pace.late");
