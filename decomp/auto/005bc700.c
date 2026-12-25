#include "../decomp.h"

GAME_FN(0x5bc700, CDECLCALL, uint32_t, Duel_Step, (void)) {
    uint32_t fn = GAME_VAR(uint32_t, Duel_Steps + 4 * ((GAME_VAR(uint32_t, Duel_PhaseStep) & 0xffff) >> 8));
    if (fn == 0) {
        uint32_t c = (uint8_t)(GAME_VAR(uint8_t, Duel_Phase) >> 2) & 0x30;
        uint32_t d = GAME_VAR(uint32_t, Duel_Seats) & 0xfe4f;
        GAME_VAR(uint16_t, Duel_Seats) = (uint16_t)(c | d);
        return 1;
    }
    if (GAME_VAR(uint8_t, Duel_Phase) & 0x10) {
        if (CALL(Net_Receive) == 0)
            return 1;
    }
    if (CALL(Game_CheckObj1308) == 0)
        CALL(Cursor_MoveByKeys);
    if (CALL_CDECL(0x5bdc40) == 0 && CALL(Event_RunNext) == 0) {
        uint32_t idx = (GAME_VAR(uint32_t, Duel_PhaseStep) & 0xffff) >> 8;
        if (CALL_THIS(GAME_VAR(uint32_t, Duel_Steps + 4 * idx), idx) != 0) {
            uint32_t v = GAME_VAR(uint32_t, Duel_PhaseStep);
            uint32_t lo = v & 0xff;
            uint32_t d = ((v & 0xff00) + 0x100) ^ lo;
            GAME_VAR(uint16_t, Duel_TurnStep) &= 0xff;
            GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)d;
        }
    }
    CALL(Zone_ShowBlocked);
    return 0;
}
