#include "../decomp.h"

GAME_FN(0x5b4df0, CDECLCALL, uint32_t, Cpu_WantsDarkDoor, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(Cpu_HasNoCopyOut, param_1, param_2) != 0) {
        uint32_t side = 1 - (*(uint8_t *)(param_1 + 2) & 1);
        if ((int32_t)CALL(Field_CountMonstersIf, side, 0, 1) > 0) {
            return 1;
        }
    }
    return 0;
}
