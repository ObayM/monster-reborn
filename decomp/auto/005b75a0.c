#include "../decomp.h"

GAME_FN(0x5b75a0, CDECLCALL, uint32_t, Cpu_StepSummon, (void)) {
    uint32_t side;
    int32_t idx;
    uint32_t entry, r;
    uint8_t *row;

    if (Cpu_SubStep != 0) {
        return 1;
    }

    side = Duel_Phase & 1;
    if (CALL(Cpu_CanAffordChainEnergy, side) != 0) {
        side = Duel_Phase & 1;
        row = (uint8_t *)(uintptr_t)(ADDR(Player_State) + side * 0xd44);
        if ((FIELD(uint32_t, row, 0) & 0x20000) == 0) {
            if (CALL(Player_CanNormalSummon, side) != 0 ||
                CALL(Player_CanSetMonster, Duel_Phase & 1) != 0) {
                idx = (int32_t)CALL(Cpu_PickSummon, Duel_Phase & 1);
                if (idx < 0) {
                    Cpu_SubStep = (uint8_t)(Cpu_SubStep + 1);
                    return 0;
                }
                side = Duel_Phase & 1;
                row = (uint8_t *)(uintptr_t)(ADDR(Player_State) + side * 0xd44);
                entry = FIELD(uint32_t, row, 4 + idx * 4) & 0xfff;
                r = CALL(Cpu_PickSummonPosition, side, entry, 0, 0);
                if (CALL(Cpu_Summon, Duel_Phase & 1, (uint32_t)idx, r) == 0) {
                    return 0;
                }
            }
        }
    }
    Cpu_SubStep = (uint8_t)(Cpu_SubStep + 1);
    return 0;
}
