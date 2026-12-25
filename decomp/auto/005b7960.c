#include "../decomp.h"

GAME_FN(0x5b7960, CDECLCALL, uint32_t, Cpu_StepPositions, (void))
{
    uint8_t step = Cpu_SubStep;
    if (step > 1) return 1;
    if (!step) { if (CALL(Cpu_UseMonsters, Duel_Phase & 1)) return 0; Cpu_PlaceStep = 0; } else for (; Cpu_PlaceStep <= 4; Cpu_PlaceStep++) if (CALL(Cpu_SetPosition, Duel_Phase & 1, Cpu_PlaceStep, 1)) return 0;
    Cpu_SubStep++;
    return 0;
}
