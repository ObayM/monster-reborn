#include "../decomp.h"

/* advances a per-index 16-bit state word's low byte until it reaches param2 */
GAME_FN(0x5be880, CDECLCALL, void, sub_5be880, (uint32_t param1, uint32_t param2))
{
    uint16_t si;
    uint16_t *entry;
    uint16_t ax;
    uint32_t esi;

    CALL_CDECL(0x5be820, param1);
    esi = param1 & 0xffff;
    entry = (uint16_t *)(0xa53ccc + esi * 2);
    si = (uint16_t)param2;
    ax = *entry;
    while ((uint16_t)(ax & 0xff) < si) {
        uint32_t eax = (uint32_t)ax;
        uint32_t edx = ((eax + 1) & 0xff) ^ (eax & 0xff);
        edx ^= eax;
        *entry = (uint16_t)edx;
        GAME_VAR(uint16_t, 0xa53cca) = (uint16_t)(GAME_VAR(uint16_t, 0xa53cca) + 1);
        ax = *entry;
    }
}
