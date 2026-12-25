#include "../decomp.h"

/* fills the global descriptor from two 2D vectors and latches state 5 if the descriptor is idle */
GAME_FN(0x48d0f0, THISCALL, void, Spotlight_ShowRect, (uint8_t *self, void *param_2, void *param_3)) {
    uint32_t v1 = FIELD(uint32_t, param_2, 4);
    uint32_t g = DuelTransition_Instance;
    if (g != 0) {
        FIELD(uint32_t, g, 0x14) = FIELD(uint32_t, param_2, 0);
        g = DuelTransition_Instance;
        FIELD(uint32_t, g, 0x18) = v1;
        if (param_3 != 0) {
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 0x1c) = FIELD(uint32_t, param_3, 0);
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 0x20) = FIELD(uint32_t, param_3, 4);
        } else {
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 0x1c) = 0;
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 0x20) = 0;
        }
        g = DuelTransition_Instance;
        if (g != 0 && FIELD(uint8_t, g, 4) == 0) {
            FIELD(uint8_t, g, 5) = 1;
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 8) = 5;
            g = DuelTransition_Instance;
            FIELD(uint32_t, g, 0x10) = 0x20;
            FIELD(uint8_t, self, 0x11) = 1;
            return;
        }
    }
    FIELD(uint8_t, self, 0x11) = 1;
}
