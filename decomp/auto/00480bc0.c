#include "../decomp.h"

/* sets state fields at +0x9c/+0xa0/+0xa4, then calls the vtable[2] method on the embedded object at +0x10 for slots 1,3,5,7,9 */
GAME_FN(0x480bc0, THISCALL, void, sub_480bc0, (uint32_t self, uint32_t param)) {
    uint32_t i;
    FIELD(uint32_t, self, 0x9c) = param;
    FIELD(uint32_t, self, 0xa0) = 6;
    FIELD(uint32_t, self, 0xa4) = 0;
    for (i = 1; (int32_t)i < 10; i += 2) {
        uint32_t sub = self + 0x10;
        uint32_t cmp = (uint32_t)((uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1);
        uint32_t c = (param == cmp) ? 1 : 0;
        CALL_THIS(FIELD(uint32_t, sub, 0) + 8 ? FIELD(uint32_t, FIELD(uint32_t, sub, 0), 8) : 0, sub, i + c * 10 + 0x1a, 0xffffffff);
    }
}
