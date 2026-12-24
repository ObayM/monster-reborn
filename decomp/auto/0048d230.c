#include "../decomp.h"

/* clears a flag on a global object and on this object */
GAME_FN(0x48d230, THISCALL, void, sub_48d230, (uint8_t *self)) {
    uint8_t *g = GAME_VAR(uint8_t *, 0x5f3400);
    if (g != NULL) {
        *(uint8_t *)(g + 5) = 0;
    }
    *(uint8_t *)(self + 0x11) = 0;
}
