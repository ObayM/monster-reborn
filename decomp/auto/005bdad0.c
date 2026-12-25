#include "../decomp.h"

GAME_FN(0x5bdad0, CDECLCALL, uint32_t, Net_IsWaiting, (void)) {
    int32_t eax;
    int32_t edx;

    if ((GAME_VAR(uint32_t, Command_State) & 0x4000) != 0) {
        return 0;
    }

    {
        uint8_t al = GAME_VAR(uint8_t, Duel_Phase);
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

    edx = (int32_t)GAME_VAR(uint32_t, Pending_Questions);
    edx = (int32_t)((uint32_t)edx << 7);
    edx >>= 28;
    edx += eax;

    if (edx > 0) {
        return 1;
    }
    return 0;
}
