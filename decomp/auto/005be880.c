#include "../decomp.h"

GAME_FN(0x5be880, CDECLCALL, void, Trunk_AddUpTo, (uint32_t param1, uint32_t param2))
{
    uint16_t si;
    uint16_t *entry;
    uint16_t ax;
    uint32_t esi;

    CALL(sub_5be820, param1);
    esi = param1 & 0xffff;
    entry = (uint16_t *)(ADDR(Trunk_Cards) + esi * 2);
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
