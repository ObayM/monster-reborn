#include "../decomp.h"

GAME_FN(0x579890, CDECLCALL, void, Trigger_Release, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Trigger_State);
    if ((v & 0x8000) == 0) {
        uint8_t a = GAME_VAR(uint8_t, Duel_Phase);
        if ((a & 0x10) && (((GAME_VAR(uint8_t, Duel_Seats) ^ a) & 1) != 0)) {
            uint32_t local = 0;
            CALL(Net_Send, 0xf058, &local, 2);
            return;
        }
        {
            uint8_t lo = GAME_VAR(uint8_t, Trigger_State);
            uint32_t x = ((v - 1) ^ lo) & 0xff;
            GAME_VAR(uint16_t, Trigger_State) ^= (uint16_t)x;
        }
    }
}
