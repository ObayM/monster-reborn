/* The six phase buttons of a duel (vtable PhaseButtons_Vtable, Phase_Buttons) and the banner with the phase's name (PhaseName_Vtable) */
#pragma once
#include "std.h"
#include "screen_object.h"
#include "image_list.h"

typedef struct PhaseName {
    ScreenObject base;          /* 0x00 */
    Layout pictures;            /* 0x10  duel/phase_name/phase_name.txt */
    int32_t player;             /* 0x9c */
    int32_t phase;              /* 0xa0  -1 nothing shown, 6 a new turn */
    int32_t time;               /* 0xa4 */
} PhaseName;
_Static_assert(sizeof(PhaseName) == 0xa8, "PhaseName");
_Static_assert(offsetof(PhaseName, phase) == 0xa0, "PhaseName.phase");

typedef struct PhaseButtons {
    ScreenObject base;          /* 0x000 */
    PhaseName name;             /* 0x010 */
    Layout pictures;            /* 0x0b8  duel/phase/phase.txt */
    int32_t player;             /* 0x144 */
    int32_t phase;              /* 0x148 */
    int32_t glow;               /* 0x14c */
    int32_t reveal;             /* 0x150  to 0x200 as the names come in */
    int32_t clicked;            /* 0x154  -1 none */
} PhaseButtons;
_Static_assert(offsetof(PhaseButtons, pictures) == 0xb8, "PhaseButtons.pictures");
_Static_assert(offsetof(PhaseButtons, player) == 0x144, "PhaseButtons.player");
_Static_assert(sizeof(PhaseButtons) == 0x158, "PhaseButtons");
