#include "../decomp.h"

/* runs the current step of the battle phase; when a step is finished, the substep is cleared and the next step begins */
GAME_FN(0x5a4090, CDECLCALL, uint32_t, Battle_Run, (uint32_t arg)) {
    uint32_t step = (uint32_t)GAME_VAR(uint16_t, ADDR(Duel_Phase)) >> 8;
    uint32_t fn = GAME_VAR(uint32_t, ADDR(Battle_Steps) + step * 4);
    if (fn == 0)
        return 1;
    if (CALL_CDECL(fn, arg) != 0) {
        uint32_t phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
        uint32_t low_byte = Duel_Phase;
        Duel_PhaseStep = Duel_PhaseStep & 0xff00;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = (uint16_t)(((phase & 0xff00) + 0x100) ^ low_byte);
    }
    return 0;
}
