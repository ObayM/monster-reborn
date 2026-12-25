#include "../decomp.h"

GAME_FN(0x5a9060, CDECLCALL, uint32_t, Discard_Step, (void)) {
    if ((GAME_VAR(uint32_t, Command_State) & 0x4000) == 0 && GAME_VAR(uint16_t, Event_Count) == 0) {
        uint32_t idx = GAME_VAR(uint32_t, Duel_Seats) & 1;
        if (GAME_VAR(uint8_t, Player_HandCount + idx * 0xd44) == 0) {
            return 1;
        }
        if (GAME_VAR(uint8_t, Discard_Left) == 0) {
            return 1;
        }
        if (CALL(Discard_PickCard, GAME_VAR(uint32_t, Question_Arg2) & 0xffff) != 0) {
            uint32_t v = GAME_VAR(uint32_t, Discard_Left);
            GAME_VAR(uint32_t, Discard_Left) = v ^ (((v - 1) ^ v) & 0xff);
        }
    }
    return 0;
}
