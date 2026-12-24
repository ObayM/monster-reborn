#include "../decomp.h"

/* allocates and initializes a 0x30-byte PcT object */
GAME_FN(0x546d20, CDECLCALL, uint32_t, PcT_Alloc_546d20, (void)) {
    uint32_t p = CALL_CDECL(0x54a1d0, 0x30);
    if (p != 0) {
        *(uint32_t *)(p + 0x00) = 0x5dc8b4;
        *(uint32_t *)(p + 0x08) = 0;
        *(uint32_t *)(p + 0x04) = 0;
        *(uint32_t *)(p + 0x0c) = 0;
        *(uint32_t *)(p + 0x10) = 0;
        *(uint32_t *)(p + 0x14) = 0;
        *(uint32_t *)(p + 0x28) = 0;
        *(uint32_t *)(p + 0x2c) = 0;
        return p;
    }
    return 0;
}
