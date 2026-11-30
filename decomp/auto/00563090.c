#include "../decomp.h"

/* destructor-like reset: sets vtable and frees three buffers at +0x2c, +0x3c, +0x4c, zeroing their triples */
GAME_FN(0x563090, THISCALL, void, sub_563090, (uint32_t *self)) {
    self[0] = 0x5dccb8;
    CALL_CDECL(0x54a2d0, self[0x13]);
    self[0x13] = 0;
    self[0x14] = 0;
    self[0x15] = 0;
    CALL_CDECL(0x54a2d0, self[0xf]);
    self[0xf] = 0;
    self[0x10] = 0;
    self[0x11] = 0;
    CALL_CDECL(0x54a2d0, self[0xb]);
    self[0xb] = 0;
    self[0xc] = 0;
    self[0xd] = 0;
}
