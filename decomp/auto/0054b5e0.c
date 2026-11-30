#include "../decomp.h"

/* sets the byte flag at +0x11; when it changes, notifies a global object with the inverted value */
GAME_FN(0x54b5e0, THISCALL, void, Flag_Set_54b5e0, (uint8_t *self, uint32_t value)) {
    uint8_t v = (uint8_t)value;
    if (self[0x11] != v) {
        self[0x11] = v;
        uint32_t r = CALL_STD(0x494680, (uint32_t)(v == 0));
        CALL_THIS(0x566d00, r + 0x14, (uint32_t)(v == 0));
    }
}
