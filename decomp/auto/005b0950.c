#include "../types/cpu.h"

/* put the table back as it was before the battle was thought through */
GAME_FN(0x5b0950, CDECLCALL, uint32_t, Cpu_RestoreField, (uint32_t side)) {
    Player *player = PLAYER_OF(side);
    uint16_t attacked = player->has_attacked;
    player->can_attack = CPU_PLAN.saved_can_attack;
    CPU_PLAN.will_attack = attacked;
    player->has_attacked = CPU_PLAN.saved_has_attacked;
    CALL(MemCopy, PLACE_OF(0, 0), &CPU_PLAN.saved_monsters[0][0], 0x2d0);
    return CALL(MemCopy, PLACE_OF(1, 0), &CPU_PLAN.saved_monsters[1][0], 0x2d0);
}
