#include "../decomp.h"

/* 47fcb0 with its own position plus what the object at 0xe8 reports */
GAME_FN(0x43faa0, THISCALL, uint32_t, MoveTo_43faa0, (uint8_t *self))
{
    uint32_t x, y;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0xe8), 0x10), self + 0xe8, &x, &y);
    return CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), FIELD(uint32_t, self, 0x1c) + x, FIELD(uint32_t, self, 0x20) + y);
}
