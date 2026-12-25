#include "../types/cpu.h"

/* runs one step of the computer's turn, the steps are the functions in Cpu_TurnSteps */
GAME_FN(0x5b7bd0, CDECLCALL, uint32_t, Cpu_RunTurn, (void)) {
    if (!DUEL.turn_step && !DUEL.turn_substep)
        CALL(MemZero, ADDR(Cpu_MainStep), sizeof(CpuPlan));

    uint32_t step = GAME_VAR(uint32_t, ADDR(Cpu_TurnSteps) + DUEL.turn_step * 4);
    if (!step) {
        DUEL.turn_step = 0;
        return 1;
    }
    if (CALL_CDECL(step))
        Duel_TurnStep = (uint8_t)(DUEL.turn_step + 1);
    return 0;
}
