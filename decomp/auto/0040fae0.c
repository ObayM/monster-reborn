#include "../decomp.h"

/* returns 1 if the object's flag at 0x20 is clear and the virtual-ish check at 0x54b2b0 succeeds */
GAME_FN(0x40fae0, THISCALL, uint32_t, sub_40fae0, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL_THIS(0x54b2b0, self) != 0) {
            return 1;
        }
    }
    return 0;
}
