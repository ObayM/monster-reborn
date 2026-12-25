#include "../types/cpu.h"

/* Runs one step of the computer's main phase, the step functions come from Cpu_MainSteps */
GAME_FN(0x5b7b50, CDECLCALL, uint32_t, Cpu_RunMainPhase, (void)) {
    uint32_t state = DUEL.phase.player ? Player1_State : Player_State;

    if (state & (1 << PLAYER_FLAG_SKIP_TURN)) return 1;

    uint32_t fn = GAME_VAR(uint32_t, ADDR(Cpu_MainSteps) + 4 * CPU_PLAN.step);
    if (!fn) return 1;

    if (CALL_CDECL(fn)) {
        CPU_PLAN.substep = 0;
        CPU_PLAN.position_place = 0;
        CPU_PLAN.step++;
    }
    return 0;
}
