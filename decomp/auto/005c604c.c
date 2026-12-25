#include "../decomp.h"

/* exception::~exception */
GAME_FN(0x5c604c, THISCALL, void, exception_destructor, (uint32_t *self)) {
    self[0] = 0x5ddd90;
    if (self[2]) CALL(sub_54a2d0, self[1]);
}
