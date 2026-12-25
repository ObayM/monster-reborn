#include "../types/tutorial.h"

typedef struct SpotlightPoint {
    uint32_t x;
    uint32_t y;
} SpotlightPoint;

/* gives the transition the rectangle to keep bright and latches state 5 if it is idle */
GAME_FN(0x48d0f0, THISCALL, void, Spotlight_ShowRect, (Spotlight *self, SpotlightPoint *top_left, SpotlightPoint *bottom_right)) {
    uint32_t top_y = top_left->y;
    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition != NULL) {
        FIELD(uint32_t, transition, 0x14) = top_left->x;
        transition = (uint8_t *)DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x18) = top_y;
        if (bottom_right != NULL) {
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x1c) = bottom_right->x;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x20) = bottom_right->y;
        } else {
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x1c) = 0;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x20) = 0;
        }
        transition = (uint8_t *)DuelTransition_Instance;
        if (transition != NULL && FIELD(uint8_t, transition, 4) == 0) {
            FIELD(uint8_t, transition, 5) = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x8) = 5;
            transition = (uint8_t *)DuelTransition_Instance;
            FIELD(uint32_t, transition, 0x10) = 0x20;
            self->wanted = 1;
            return;
        }
    }
    self->wanted = 1;
}
