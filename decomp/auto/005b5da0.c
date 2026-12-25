#include "../decomp.h"

GAME_FN(0x5b5da0, CDECLCALL, uint32_t, Cpu_WantsCyberStein, (uint32_t plan)) {
    uint32_t player = *(uint8_t *)(plan + 2) & 1;

    if (CALL(Player_CanBattle, player) == 0) {
        return 0;
    }
    if (CALL(Field_CountMonsters, 1 - player) != 0 && (int32_t)CALL(Cpu_CompareFields, player) >= 0) {
        return 0;
    }
    return 1;
}
