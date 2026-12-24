#include "../decomp.h"

/* returns 1 if the object's flag is clear and the delegate call succeeds */
GAME_FN(0x40fa80, THISCALL, uint32_t, sub_40fa80_40fa80, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL_THIS(0x54b220, self) != 0) {
            return 1;
        }
    }
    return 0;
}
