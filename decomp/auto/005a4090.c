#include "../decomp.h"

GAME_FN(0x5a4090, CDECLCALL, uint32_t, Battle_Run, (uint32_t param_1)) {
    uint32_t idx = (uint32_t)GAME_VAR(uint16_t, Duel_Phase) >> 8;
    uint32_t fn = GAME_VAR(uint32_t, Battle_Steps + idx * 4);
    if (fn == 0) {
        return 1;
    }
    if (CALL_CDECL(fn, param_1) != 0) {
        uint32_t w = GAME_VAR(uint16_t, Duel_Phase);
        uint32_t lo = GAME_VAR(uint8_t, Duel_Phase);
        GAME_VAR(uint16_t, Duel_PhaseStep) = GAME_VAR(uint16_t, Duel_PhaseStep) & 0xff00;
        GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)(((w & 0xff00) + 0x100) ^ lo);
    }
    return 0;
}
