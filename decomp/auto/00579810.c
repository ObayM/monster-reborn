#include "../decomp.h"

GAME_FN(0x579810, CDECLCALL, void, Trigger_Hold, (void)) {
    uint32_t v = GAME_VAR(uint32_t, Trigger_State);
    if ((v & 0x8000) == 0) {
        uint8_t a = GAME_VAR(uint8_t, Duel_Phase);
        if ((a & 0x10) != 0 && (((GAME_VAR(uint8_t, Duel_Seats) ^ a) & 1) != 0)) {
            uint32_t local = 1;
            CALL(Net_Send, 0xf058, &local, 2);
            return;
        }
        uint8_t lo = (uint8_t)v;
        uint8_t x = (uint8_t)((v + 1) ^ lo);
        GAME_VAR(uint16_t, Trigger_State) ^= (uint16_t)x;
        if (lo == 0) {
            GAME_VAR(uint16_t, Trigger_State) &= 0x80ff;
            GAME_VAR(uint16_t, Chain_AskState) &= 0xdfff;
        }
    }
}
