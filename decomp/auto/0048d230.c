#include "../decomp.h"

/* clears a flag on a global object and on this object */
GAME_FN(0x48d230, THISCALL, void, Spotlight_Hide, (uint8_t *self)) {
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(DuelTransition_Instance));
    if (g != NULL) {
        *(uint8_t *)(g + 5) = 0;
    }
    *(uint8_t *)(self + 0x11) = 0;
}
