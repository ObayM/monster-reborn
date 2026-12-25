#include "../decomp.h"

/* allocates a 0x1c-byte object, initialises vtable pointers (virtual-base style layout), returns pointer to the embedded base subobject */
GAME_FN(0x492080, CDECLCALL, uint32_t, PcmReader_Create, (void)) {
    uint8_t *p = (uint8_t *)CALL(Mem_Alloc, 0x1c, 0);
    if (p == NULL) {
        return 0;
    }
    FIELD(uint32_t, p, 4) = 0x5dc008;
    FIELD(uint32_t, p, 0x18) = ADDR(AudioReader_BaseVtable);
    FIELD(uint32_t, p, 0xc) = 0;
    FIELD(uint8_t, p, 0x10) = 1;
    FIELD(uint32_t, p, 0) = (ADDR(PcmReader_Vtable) + 0x34);
    {
        uint32_t d = FIELD(uint32_t, FIELD(uint32_t *, p, 4), 4);
        FIELD(uint32_t, p, d + 4) = ADDR(PcmReader_Vtable);
    }
    {
        uint32_t d = FIELD(uint32_t, FIELD(uint32_t *, p, 4), 4);
        FIELD(uint32_t, p, d) = d - 0x14;
    }
    {
        uint32_t d = FIELD(uint32_t, FIELD(uint32_t *, p, 4), 4);
        return (uint32_t)(p + d + 4);
    }
}
