#include "../decomp.h"

/* if the sub-object at +0x1308 exists and its byte at +4 is zero, tail-calls vtable[1] of the embedded object at +0x1304 */
GAME_FN(0x44dcd0, THISCALL, uint32_t, DuelField_CloseDonePopup, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0x1308);
    if (p != 0 && FIELD(uint8_t, p, 4) == 0) {
        uint32_t vt = FIELD(uint32_t, self, 0x1304);
        return CALL_THIS(FIELD(uint32_t, vt, 4), self + 0x1304);
    }
    return p;
}
