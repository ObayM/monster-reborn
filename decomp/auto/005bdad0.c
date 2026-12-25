#include "../decomp.h"

/* returns 1 when a gameplay condition (flag bit, mode check, and a shifted global counter) is active */
GAME_FN(0x5bdad0, CDECLCALL, uint32_t, CheckCondition_5bdad0, (void)) {
    int32_t eax;
    int32_t edx;

    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x4000) != 0) {
        return 0;
    }

    {
        uint8_t al = GAME_VAR(uint8_t, 0xa577fa);
        if ((al & 0x10) == 0) {
            eax = 0;
        } else {
            uint8_t cl = (uint8_t)~GAME_VAR(uint8_t, Duel_Seats);
            cl ^= al;
            if ((cl & 0x01) != 0) {
                eax = 0;
            } else {
                eax = 1;
            }
        }
    }

    edx = (int32_t)GAME_VAR(uint32_t, 0xa58260);
    edx = (int32_t)((uint32_t)edx << 7);
    edx >>= 28;
    edx += eax;

    if (edx > 0) {
        return 1;
    }
    return 0;
}
