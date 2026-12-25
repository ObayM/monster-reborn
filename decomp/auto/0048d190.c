#include "../types/tutorial.h"

typedef struct SpotlightPoint {
    uint32_t x;
    uint32_t y;
} SpotlightPoint;

/* gives the transition a circle to keep bright and starts state 4 when it is idle */
GAME_FN(0x48d190, THISCALL, uint32_t, Spotlight_ShowCircle, (Spotlight *self, SpotlightPoint *center, uint32_t radius)) {
    uint32_t y = center->y;
    uint32_t x;
    uint8_t *transition = (uint8_t *)DuelTransition_Instance;
    if (transition == NULL) {
        self->wanted = 1;
        return (uint32_t)center;
    }
    x = center->x;
    FIELD(uint32_t, transition, 0x14) = x;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x18) = y;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x1c) = radius;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x20) = radius;
    transition = (uint8_t *)DuelTransition_Instance;
    if (transition == NULL) {
        self->wanted = 1;
        return 0;
    }
    if (FIELD(uint8_t, transition, 4) != 0) {
        self->wanted = 1;
        return (uint32_t)transition;
    }
    FIELD(uint8_t, transition, 5) = 1;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 8) = 4;
    transition = (uint8_t *)DuelTransition_Instance;
    FIELD(uint32_t, transition, 0x10) = 0x20;
    self->wanted = 1;
    return (uint32_t)transition;
}
