#include "../types/tutorial.h"

typedef struct SpotlightPoint {
    uint32_t x;
    uint32_t y;
} SpotlightPoint;

/* the part of the DuelTransition object this touches; its layout is not worked out yet */
typedef struct DuelTransitionRect {
    uint8_t unknown_00[4];      /* 0x00 */
    uint8_t unknown_04;         /* 0x04  shown, checked for 0 */
    uint8_t unknown_05;         /* 0x05  set to 1 */
    uint8_t unknown_06[2];      /* 0x06 */
    uint32_t unknown_08;        /* 0x08  set to 5 */
    uint8_t unknown_0c[4];      /* 0x0c */
    uint32_t unknown_10;        /* 0x10  set to 0x20 */
    uint32_t left;              /* 0x14 */
    uint32_t top;               /* 0x18 */
    uint32_t right;             /* 0x1c */
    uint32_t bottom;            /* 0x20 */
} DuelTransitionRect;

/* gives the transition the rectangle to keep bright and latches state 5 if it is idle */
GAME_FN(0x48d0f0, THISCALL, void, Spotlight_ShowRect, (Spotlight *self, SpotlightPoint *top_left, SpotlightPoint *bottom_right)) {
    uint32_t top_y = top_left->y;
    DuelTransitionRect *transition = (DuelTransitionRect *)DuelTransition_Instance;
    if (transition != NULL) {
        transition->left = top_left->x;
        transition = (DuelTransitionRect *)DuelTransition_Instance;
        transition->top = top_y;
        if (bottom_right != NULL) {
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->right = bottom_right->x;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->bottom = bottom_right->y;
        } else {
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->right = 0;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->bottom = 0;
        }
        transition = (DuelTransitionRect *)DuelTransition_Instance;
        if (transition != NULL && transition->unknown_04 == 0) {
            transition->unknown_05 = 1;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->unknown_08 = 5;
            transition = (DuelTransitionRect *)DuelTransition_Instance;
            transition->unknown_10 = 0x20;
            self->wanted = 1;
            return;
        }
    }
    self->wanted = 1;
}
