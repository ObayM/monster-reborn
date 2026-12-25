#include "../decomp.h"

GAME_FN(0x5ba960, CDECLCALL, uint32_t, Chain_Receive, (uint32_t selector, uint32_t src))
{
    uint8_t *base;
    uint32_t idx;
    uint32_t ret;
    uint16_t u;
    uint32_t eax;

    if (selector != 0) {
        idx = GAME_VAR(uint32_t, Chain_Count) & 0xffffu;
        base = (uint8_t *)(Chain_Links + idx * 0x14u);
    } else {
        idx = GAME_VAR(uint32_t, Waiting_Count) & 0xffffu;
        base = (uint8_t *)(Waiting_Effects + idx * 0x14u);
    }

    ret = CALL(MemCopy, (uint32_t)base, src, 0x14u);

    FIELD(uint16_t, base, 2) = (uint16_t)(FIELD(uint16_t, base, 2) & 0x7fffu);
    FIELD(uint16_t, base, 4) = (uint16_t)(FIELD(uint16_t, base, 4) & 0xffe0u);

    if (selector != 0) {
        GAME_VAR(uint16_t, Chain_Count) = (uint16_t)(GAME_VAR(uint16_t, Chain_Count) + 1u);
    } else {
        GAME_VAR(uint16_t, Waiting_Count) = (uint16_t)(GAME_VAR(uint16_t, Waiting_Count) + 1u);
    }

    u = FIELD(uint16_t, base, 2);
    eax = (ret & 0xffff0000u) | (uint32_t)u;

    if (((uint8_t)(u & 0x3eu) <= 0x14u) && ((u & 0x3000u) == 0u)) {
        return CALL(Place_ChangeFlag, (uint32_t)(u & 1u), (uint32_t)((u >> 1) & 0x1fu), 1u, 1u);
    }
    return eax;
}
