#include "../decomp.h"

/* runs the duel's current step; returns 1 while it has to wait for something */
GAME_FN(0x5bc700, CDECLCALL, uint32_t, Duel_Step, (void)) {
    uint32_t step_fn = GAME_VAR(uint32_t, ADDR(Duel_Steps) + 4 * ((GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xffff) >> 8));
    if (step_fn == 0) {
        /* the steps are over: the seats keep the duel's result and a replay is marked done */
        uint32_t result_bits = (uint8_t)(Duel_Phase >> 2) & 0x30;
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0xfe4f;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)(result_bits | seats);
        return 1;
    }
    if (Duel_Phase & 0x10) {
        if (CALL(Net_Receive) == 0)
            return 1;
    }
    if (CALL(Selection_IsOpen) == 0)
        CALL(Cursor_MoveByKeys);
    if (CALL_CDECL(0x5bdc40) == 0 && CALL(Event_RunNext) == 0) {
        uint32_t step = (GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xffff) >> 8;
        if (CALL_THIS(GAME_VAR(uint32_t, ADDR(Duel_Steps) + 4 * step), step) != 0) {
            /* the step finished: on to the next one, and the turn step starts over */
            uint32_t phase_word = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
            uint32_t low_byte = phase_word & 0xff;
            uint32_t next_word = ((phase_word & 0xff00) + 0x100) ^ low_byte;
            Duel_TurnStep &= 0xff;
            Duel_PhaseStep = (uint16_t)next_word;
        }
    }
    CALL(Zone_ShowBlocked);
    return 0;
}
