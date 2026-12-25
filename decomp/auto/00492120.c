#include "../decomp.h"

/* deleting destructor, called on the virtual base at 0x18 */
GAME_FN(0x492120, THISCALL, uint8_t *, PcmReader_Delete, (uint8_t *self, uint32_t flags))
{
    uint8_t *obj = self - FIELD(uint32_t, self, -4) - 0x18;
    FIELD(uint32_t, obj, 0) = 0x5dc004;
    FIELD(uint32_t, obj + FIELD(uint32_t, FIELD(uint32_t, obj, 4), 4), 4) = ADDR(PcmReader_Vtable);
    uint32_t base = FIELD(uint32_t, FIELD(uint32_t, obj, 4), 4);
    FIELD(uint32_t, obj, base) = base - 0x14;
    uint32_t *held = FIELD(uint32_t *, obj, 0xc);
    if (held) CALL_THIS(FIELD(uint32_t, *held, 8), held, 1);
    FIELD(uint32_t, obj, 0xc) = 0;
    FIELD(uint32_t, obj, 0x18) = ADDR(AudioReader_BaseVtable);
    if (flags & 1) CALL(Mem_Free, obj);
    return obj;
}
