#include "../decomp.h"

GAME_FN(0x563090, THISCALL, void, TextStyle_Destroy, (uint32_t *self)) {
    self[0] = 0x5dccb8;
    CALL(Mem_Free, self[0x13]);
    self[0x13] = 0;
    self[0x14] = 0;
    self[0x15] = 0;
    CALL(Mem_Free, self[0xf]);
    self[0xf] = 0;
    self[0x10] = 0;
    self[0x11] = 0;
    CALL(Mem_Free, self[0xb]);
    self[0xb] = 0;
    self[0xc] = 0;
    self[0xd] = 0;
}
