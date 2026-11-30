#include "../decomp.h"

/* virtual wrapper: calls vtbl[0xd8], then vtbl[0xe0](a, b, flag, 0); on failure calls two helpers */
GAME_FN(0x4abdd0, THISCALL, uint32_t, sub_4abdd0, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t flag;
    uint32_t r;
    CALL_THIS(((uint32_t *)*self)[0xd8 / 4], self);
    if ((uint8_t)c == 0 && FIELD(uint8_t, self, 0x79) == 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    r = CALL_THIS(((uint32_t *)*self)[0xe0 / 4], self, a, b, flag, 0);
    if (r == 0) {
        CALL_THIS(0x4ac110, self);
        CALL_THIS(0x4ac1b0, self, 0);
        r = 0;
    }
    return r;
}
