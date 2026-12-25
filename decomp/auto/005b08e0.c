#include "../types/cpu.h"

/* keep the table and both players' attack marks, so the battle can be thought through on the real field */
GAME_FN(0x5b08e0, CDECLCALL, uint32_t, Cpu_SaveField, (uint32_t side)) {
    Player *player = PLAYER_OF(side);
    CPU_PLAN.saved_can_attack = player->can_attack;
    CPU_PLAN.saved_has_attacked = player->has_attacked;
    CALL(MemCopy, &CPU_PLAN.saved_monsters[0][0], PLACE_OF(0, 0), 0x2d0);
    return CALL(MemCopy, &CPU_PLAN.saved_monsters[1][0], PLACE_OF(1, 0), 0x2d0);
}
