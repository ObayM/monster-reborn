#include "../decomp.h"

/* clears flag at +0x210; if it was set, deletes the object at +0x214 via its vtable[0x24/4](1) */
GAME_FN(0x5479e0, THISCALL, uint32_t, Pad_DropDevice, (uint8_t *self)) {
    uint8_t flag = FIELD(uint8_t, self, 0x210);
    FIELD(uint8_t, self, 0x210) = 0;
    if (flag == 0) {
        FIELD(uint32_t, self, 0x214) = 0;
    } else {
        uint32_t *obj = FIELD(uint32_t *, self, 0x214);
        FIELD(uint32_t, self, 0x214) = 0;
        if (obj != NULL) {
            CALL_THIS(((uint32_t *)*obj)[0x24 / 4], obj, 1);
            return 0;
        }
    }
    return 0;
}
