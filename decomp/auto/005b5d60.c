#include "../decomp.h"

GAME_FN(0x5b5d60, CDECLCALL, uint32_t, Cpu_WantsValkyrion, (uint32_t param_1)) {
    uint32_t side = *(uint8_t *)(param_1 + 2) & 1;
    uint32_t r = CALL(Player_CanBattle, side);
    if (r != 0) {
        r = CALL(Field_CountMonsters, 1 - side);
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}
