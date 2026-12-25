#include "../decomp.h"

/* per-frame check: returns 1 if the active slot or the countdown byte is zero, else decrements the countdown when sub_5a8e10 says so */
GAME_FN(0x5a9060, CDECLCALL, uint32_t, sub_5a9060, (void)) {
    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x4000) == 0 && GAME_VAR(uint16_t, 0xa558a8) == 0) {
        uint32_t idx = GAME_VAR(uint32_t, Duel_Seats) & 1;
        if (GAME_VAR(uint8_t, Player_HandCount + idx * 0xd44) == 0) {
            return 1;
        }
        if (GAME_VAR(uint8_t, 0xa55d3c) == 0) {
            return 1;
        }
        if (CALL(sub_5a8e10, GAME_VAR(uint32_t, 0xa57814) & 0xffff) != 0) {
            uint32_t v = GAME_VAR(uint32_t, 0xa55d3c);
            GAME_VAR(uint32_t, 0xa55d3c) = v ^ (((v - 1) ^ v) & 0xff);
        }
    }
    return 0;
}
