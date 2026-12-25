#include "../decomp.h"

GAME_FN(0x5b1e50, CDECLCALL, uint32_t, Cpu_WantsRegulationOfTribe, (uint8_t *param_1)) {
    uint8_t flags = GAME_VAR(uint8_t, Duel_Phase);
    uint32_t objBit = param_1[2] & 1;
    uint32_t globalBit = flags & 1;

    if (globalBit == 1 - objBit && (flags & 0xe) == 0) {
        if (!((int32_t)CALL(Cpu_CompareFields, objBit) > 0)) {
            uint32_t newObjBit = param_1[2] & 1;
            uint32_t player = 1 - newObjBit;
            if (CALL(Field_CountMonstersIf, player, 1, 1) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
