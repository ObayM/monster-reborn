#include "../decomp.h"

/* exception::~exception */
GAME_FN(0x5c604c, THISCALL, void, Exception_Destruct, (uint32_t *self)) {
    self[0] = ADDR(Exception_Vtable);
    if (self[2]) CALL(Mem_Free, self[1]);
}
