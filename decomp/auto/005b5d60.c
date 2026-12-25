#include "../decomp.h"

GAME_FN(0x5b5d60, CDECLCALL, uint32_t, Cpu_WantsValkyrion, (uint32_t plan)) {
    uint32_t player = *(uint8_t *)(plan + 2) & 1;

    if (CALL(Player_CanBattle, player) != 0 && CALL(Field_CountMonsters, 1 - player) == 0) {
        return 1;
    }
    return 0;
}
