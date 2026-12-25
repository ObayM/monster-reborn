#include "../decomp.h"

GAME_FN(0x5b5da0, CDECLCALL, uint32_t, Cpu_WantsCyberStein, (uint32_t param_1)) {
    uint8_t flag = FIELD(uint8_t, (void *)param_1, 2) & 1;

    if (CALL(Player_CanBattle, flag) == 0) {
        return 0;
    }

    if (CALL(Field_CountMonsters, 1 - (uint32_t)flag) != 0) {
        if ((int32_t)CALL(Cpu_CompareFields, flag) >= 0) {
            return 0;
        }
    }

    return 1;
}
