#include "../decomp.h"

/* resets state fields; releases the owned object, or frees the library and calls the virtual cleanup */
GAME_FN(0x546820, THISCALL, uint32_t, sub_546820_546820, (uint32_t *self)) {
    uint32_t *obj = (uint32_t *)self[4];
    self[2] = 0;
    self[1] = 0;
    self[3] = 0;
    if (obj != NULL) {
        uint32_t r = CALL_THIS(((uint32_t *)obj[0])[2], obj);
        self[4] = 0;
        return r != 0 ? 1 : 0;
    }
    if (self[5] != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1cc), self[5]);
        self[5] = 0;
    }
    CALL_THIS(((uint32_t *)self[0])[10], self);
    return 0;
}
