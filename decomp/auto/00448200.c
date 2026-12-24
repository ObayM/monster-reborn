#include "../decomp.h"

/* returns 1 when the object's state field is one of 1, 3 or 5 */
GAME_FN(0x448200, THISCALL, uint32_t, Obj_IsOddState_448200, (void *self)) {
    uint32_t v = FIELD(uint32_t, self, 0xc4);
    if (v == 1 || v == 3 || v == 5) {
        return 1;
    }
    return 0;
}
