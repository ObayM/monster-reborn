#include "../decomp.h"

/* dispatches based on flags at p[4] and p[6]; returns the high half of eax */
GAME_FN(0x588380, CDECLCALL, uint32_t, sub_588380, (uint8_t *p)) {
    uint32_t ecx = (uint32_t)p[6] & 1u;
    if ((p[4] & 4u) == 0) {
        uint32_t edx = (uint32_t)GAME_VAR(uint8_t, Duel_Phase) & 1u;
        uint32_t eax = ((uint32_t)p & 0xffff0000u) | (uint32_t)*(uint16_t *)p;
        edx = (edx != ecx) ? 1u : 0u;
        edx = (edx << 4) | 3u;
        uint32_t r = CALL(Dispatch_579790, ecx, eax, edx);
        return r & 0xffff0000u;
    }
    return (uint32_t)p & 0xffff0000u;
}
