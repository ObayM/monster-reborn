#include "../decomp.h"

/* allocates and initializes a 0x44-byte polymorphic object with embedded base at offset 0, returns base pointer */
GAME_FN(0x4915c0, CDECLCALL, uint32_t, AcmReader_Create, (void)) {
    uint32_t p = CALL(Mem_Alloc, 0x44);
    if (p == 0) {
        return 0;
    }
    *(uint32_t *)(p + 0x00) = ADDR(AcmReader_Vbtable);
    *(uint32_t *)(p + 0x40) = ADDR(AudioReader_BaseVtable);
    {
        uint32_t v = *(uint32_t *)(p + 0x00);
        uint32_t d = *(uint32_t *)(v + 0x04);
        *(uint32_t *)(p + d) = ADDR(AcmReader_Vtable);
    }
    {
        uint32_t v = *(uint32_t *)(p + 0x00);
        uint32_t d = *(uint32_t *)(v + 0x04);
        *(uint32_t *)(p + d - 4) = d - 0x40;
    }
    *(uint32_t *)(p + 0x04) = 0;
    *(uint32_t *)(p + 0x08) = 0;
    *(uint32_t *)(p + 0x0c) = 0;
    *(uint32_t *)(p + 0x10) = 0;
    *(uint32_t *)(p + 0x14) = 0;
    *(uint16_t *)(p + 0x18) = 0;
    *(uint32_t *)(p + 0x1c) = 0;
    *(uint32_t *)(p + 0x20) = 0;
    *(uint32_t *)(p + 0x24) = 0;
    *(uint32_t *)(p + 0x28) = 0;
    *(uint32_t *)(p + 0x2c) = 0;
    *(uint32_t *)(p + 0x30) = 0;
    *(uint32_t *)(p + 0x34) = 0;
    *(uint8_t *)(p + 0x38) = 1;
    {
        uint32_t v = *(uint32_t *)(p + 0x00);
        uint32_t d = *(uint32_t *)(v + 0x04);
        return p + d;
    }
}
