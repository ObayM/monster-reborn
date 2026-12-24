#include "../decomp.h"

/* asks the codec how much input it needs and makes the source ready for it */
GAME_FN(0x491810, THISCALL, uint8_t, Prepare_491810, (uint8_t *self, uint32_t size))
{
    uint32_t out = size;
    if (CALL_STD(0x5cff00, FIELD(uint32_t, self, -0x24), size, &out, 1)) out = 0;
    uint32_t *obj = FIELD(uint32_t *, self, -0xc);
    CALL_THIS(FIELD(uint32_t, *obj, 0x10), obj);
    obj = FIELD(uint32_t *, self, -0xc);
    CALL_THIS(FIELD(uint32_t, *obj, 0x14), obj, out);
    return 1;
}
