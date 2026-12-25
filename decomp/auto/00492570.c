#include "../decomp.h"

/* allocates a 0x58-byte stream-like object with a virtual base, constructs it and returns the virtual-base pointer */
GAME_FN(0x492570, CDECLCALL, uint32_t, WavFile_Create, (void)) {
    uint8_t flag = 0;
    uint8_t *p = (uint8_t *)CALL(Mem_Alloc, 0x58);
    if (p == NULL) {
        return 0;
    }
    FIELD(uint32_t, p, 0x0) = 0x5dc058;
    FIELD(uint32_t, p, 0x54) = ADDR(WavFile_BaseVtable);
    FIELD(uint8_t, p, 0x4) = flag;
    FIELD(uint32_t, p, 0x8) = 0;
    FIELD(uint32_t, p, 0xc) = 0;
    FIELD(uint32_t, p, 0x10) = 0;
    FIELD(uint32_t, p, 0x18) = 0;
    CALL(GameFile_Construct, p + 0x20);
    {
        uint32_t off = FIELD(uint32_t, FIELD(uint32_t, p, 0), 4);
        FIELD(uint32_t, p, off) = ADDR(WavFile_Vtable);
    }
    {
        uint32_t off = FIELD(uint32_t, FIELD(uint32_t, p, 0), 4);
        FIELD(uint32_t, p, off - 4) = off - 0x54;
    }
    {
        uint32_t off = FIELD(uint32_t, FIELD(uint32_t, p, 0), 4);
        return (uint32_t)(p + off);
    }
}
