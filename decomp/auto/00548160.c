#include "../decomp.h"

/* copies four dwords from src+4 into the next free slot of a 16-entry global array */
GAME_FN(0x548160, STDCALL, uint32_t, GlobalArray_Add_548160, (void *src, uint32_t unused))
{
    uint32_t count = GAME_VAR(uint32_t, 0xa3ee2c);

    if ((int32_t)count >= 0x10)
        return 0;

    uint8_t *srcb = (uint8_t *)src + 4;
    uint8_t *dst = (uint8_t *)(GAME_VAR(uint32_t, 0xa3ee14) + count * 0x14u);

    *(uint32_t *)(dst + 0x0) = *(uint32_t *)(srcb + 0x0);
    *(uint32_t *)(dst + 0x4) = *(uint32_t *)(srcb + 0x4);
    *(uint32_t *)(dst + 0x8) = *(uint32_t *)(srcb + 0x8);
    *(uint32_t *)(dst + 0xc) = *(uint32_t *)(srcb + 0xc);

    count = GAME_VAR(uint32_t, 0xa3ee2c);
    *(uint8_t *)(GAME_VAR(uint32_t, 0xa3ee14) + count * 0x14u + 0x10) = 1;

    count = GAME_VAR(uint32_t, 0xa3ee2c);
    GAME_VAR(uint32_t, 0xa3ee2c) = count + 1u;

    (void)unused;
    return 1;
}
