#include "../decomp.h"

/* returns true if flag at +0x20 is set, or if unset and the helper check succeeds */
GAME_FN(0x40faa0, THISCALL, uint32_t, sub_40faa0, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL_THIS(0x54b240, self) != 0) {
            return 1;
        }
    }
    return 0;
}
