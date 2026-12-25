#include "../decomp.h"

/* counts Cpu_SubStep up by one; the word read and written also covers the byte above it, which comes back unchanged */
static void Advance_SubStep(uint32_t state) {
    uint32_t step = ((state + 1) ^ state) & 0xff;
    uint16_t word = GAME_VAR(uint16_t, ADDR(Cpu_SubStep));
    GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) = (uint16_t)(word ^ (uint16_t)step);
}

/* the computer's step before the battle phase: use monster effects, then turn the monsters it wants to turn */
GAME_FN(0x5b76c0, CDECLCALL, uint32_t, Cpu_StepPrepareBattle, (void)) {
    uint8_t state = Cpu_SubStep;

    switch (state) {
    case 0:
        if (CALL(Cpu_UseMonsters, Duel_Phase & 1) == 0) {
            uint32_t current = Cpu_SubStep;
            Cpu_MainStep = (uint16_t)(Cpu_MainStep & 0x00ffu);  /* scan the positions from the start again */
            Advance_SubStep(current);
        }
        return 0;
    case 1:
        if ((Cpu_MainStep & 0xff00u) <= 0x400u) {
            for (;;) {
                uint32_t word = Cpu_MainStep;
                uint32_t place = (word >> 8) & 0xff;
                if (CALL(Cpu_SetPosition, Duel_Phase & 1, place, 0) != 0)
                    return 0;
                word = Cpu_MainStep;
                Cpu_MainStep = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
                if ((Cpu_MainStep & 0xff00u) > 0x400u)
                    break;
            }
            Advance_SubStep(Cpu_SubStep);
        } else {
            Advance_SubStep(state);
        }
        return 0;
    case 2:
        if (CALL(Cpu_UseMonsters, Duel_Phase & 1) == 0)
            Advance_SubStep(Cpu_SubStep);
        return 0;
    }
    return 1;
}
