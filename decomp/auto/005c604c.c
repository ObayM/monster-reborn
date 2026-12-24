#include "../decomp.h"

/* exception::~exception */
GAME_FN(0x5c604c, THISCALL, void, exception_destructor_5c604c, (uint32_t *self)) {
    self[0] = 0x5ddd90;
    if (self[2]) CALL_CDECL(0x54a2d0, self[1]);
}
