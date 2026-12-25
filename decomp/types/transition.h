/* The wipe between screens (vtable Transition_Vtable) and the small values that move it */
#pragma once
#include "std.h"

/* goes from one end to the other a step per frame (vtable Slide_Vtable) */
typedef struct Slide {
    uint32_t vtbl;              /* 0x00 */
    int32_t value;              /* 0x04 */
    int32_t from;               /* 0x08 */
    int32_t to;                 /* 0x0c */
    int32_t step;               /* 0x10  negative: one every -step frames */
    int32_t waited;             /* 0x14 */
    uint8_t done;               /* 0x18 */
    uint8_t unknown_19;         /* 0x19 */
    uint8_t unknown_1a;         /* 0x1a */
    uint8_t reverse;            /* 0x1b */
    uint8_t use_start;          /* 0x1c */
    int32_t start;              /* 0x20 */
} Slide;
_Static_assert(sizeof(Slide) == 0x24, "Slide");

/* a value moved in a fixed number of steps */
typedef struct Tween {
    int32_t value;              /* 0x00 */
    int32_t from;               /* 0x04 */
    int32_t to;                 /* 0x08 */
    int32_t steps;              /* 0x0c */
    int32_t step;               /* 0x10 */
} Tween;
_Static_assert(sizeof(Tween) == 0x14, "Tween");

typedef struct Transition {
    uint32_t vtbl;              /* 0x00 */
    SharedRef pictures[4];      /* 0x04  surfaces */
    uint8_t active;             /* 0x44 */
    uint8_t unknown_45;         /* 0x45 */
    Slide progress;             /* 0x48  0 to 0x100 */
    uint32_t kind;              /* 0x6c */
    SharedRef scenes;           /* 0x70  the SceneStack */
    uint8_t unknown_80;         /* 0x80 */
} Transition;
_Static_assert(sizeof(Transition) == 0x84, "Transition");
_Static_assert(offsetof(Transition, progress) == 0x48, "Transition.progress");
_Static_assert(offsetof(Transition, scenes) == 0x70, "Transition.scenes");
