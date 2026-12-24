#include "../decomp.h"

/* returns true if flag at +0x20 is clear and the check helper returns true */
GAME_FN(0x40fb00, THISCALL, uint32_t, sub_40fb00, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL_THIS(0x54b2d0, self) != 0) {
            return 1;
        }
    }
    return 0;
}
