#include "../decomp.h"

GAME_FN(0x5b7960, CDECLCALL, uint32_t, Cpu_StepPositions, (void))
{
    uint8_t step = GAME_VAR(uint8_t, Cpu_SubStep);
    if (step > 1) return 1;
    if (!step) { if (CALL(Cpu_UseMonsters, GAME_VAR(uint8_t, Duel_Phase) & 1)) return 0; GAME_VAR(uint8_t, 0xa579a1) = 0; } else for (; GAME_VAR(uint8_t, 0xa579a1) <= 4; GAME_VAR(uint8_t, 0xa579a1)++) if (CALL(Cpu_SetPosition, GAME_VAR(uint8_t, Duel_Phase) & 1, GAME_VAR(uint8_t, 0xa579a1), 1)) return 0;
    GAME_VAR(uint8_t, Cpu_SubStep)++;
    return 0;
}
