/* The screen's layers and the scene script running on them (vtable Transition_Vtable) */
#pragma once
#include "std.h"

typedef struct Stage {
    uint32_t vtbl;              /* 0x00 */
    SharedRef layers[4];        /* 0x04  each holds an 800x600 Surface, made when first asked for */
    uint8_t unknown_44;         /* 0x44 */
    uint8_t unknown_45;         /* 0x45 */
    uint8_t slide[0x28];        /* 0x48 */
    SharedRef script;           /* 0x70 */
    uint8_t unknown_80[4];      /* 0x80 */
} Stage;
_Static_assert(sizeof(Stage) == 0x84, "Stage");
_Static_assert(offsetof(Stage, script) == 0x70, "Stage.script");
