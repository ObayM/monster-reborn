#include "../decomp.h"

/* copies a 0x14-byte record into one of two circular buffers, masks flag bits, and optionally dispatches an event */
GAME_FN(0x5ba960, CDECLCALL, uint32_t, sub_5ba960, (uint32_t selector, uint32_t src))
{
    uint8_t *base;
    uint32_t idx;
    uint32_t ret;
    uint16_t u;
    uint32_t eax;

    if (selector != 0) {
        idx = GAME_VAR(uint32_t, 0xa55c80) & 0xffffu;
        base = (uint8_t *)(0xa55b40u + idx * 0x14u);
    } else {
        idx = GAME_VAR(uint32_t, 0xa55c84) & 0xffffu;
        base = (uint8_t *)(0xa558c0u + idx * 0x14u);
    }

    ret = CALL(MemCopy_5bde10, (uint32_t)base, src, 0x14u);

    FIELD(uint16_t, base, 2) = (uint16_t)(FIELD(uint16_t, base, 2) & 0x7fffu);
    FIELD(uint16_t, base, 4) = (uint16_t)(FIELD(uint16_t, base, 4) & 0xffe0u);

    if (selector != 0) {
        GAME_VAR(uint16_t, 0xa55c80) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c80) + 1u);
    } else {
        GAME_VAR(uint16_t, 0xa55c84) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c84) + 1u);
    }

    u = FIELD(uint16_t, base, 2);
    eax = (ret & 0xffff0000u) | (uint32_t)u;

    if (((uint8_t)(u & 0x3eu) <= 0x14u) && ((u & 0x3000u) == 0u)) {
        return CALL(Flags_CheckAndUpdate, (uint32_t)(u & 1u), (uint32_t)((u >> 1) & 0x1fu), 1u, 1u);
    }
    return eax;
}
