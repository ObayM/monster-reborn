#include "../decomp.h"

/* returns the object at offset 0xc after passing it to the handler, or zero if absent */
GAME_FN(0x443840, THISCALL, uint32_t, sub_443840, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0xc);
    if (obj != 0) {
        return CALL_THIS(0x401340, obj);
    }
    return 0;
}
