#include "../decomp.h"

/* destructor: resets vtables, calls base cleanup, frees owned buffer if flagged */
GAME_FN(0x497890, THISCALL, void, sub_497890, (uint32_t *self)) {
    self[0] = 0x5dc5a4;
    CALL_THIS(0x497550, self);
    self[7] = 0x5dc690;
    if (self[8] != 0 && *(uint8_t *)(self + 9) != 0) {
        CALL_CDECL(0x54a2d0, self[8]);
        *(uint8_t *)(self + 9) = 0;
    }
    self[8] = 0;
}
