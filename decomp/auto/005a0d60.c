#include "../types/duel.h"

GAME_FN(0x5a0d60, CDECLCALL, void, Player_UpdateAttackers, (uint32_t base, uint32_t side, uint32_t unused, int32_t clear)) {
    Player *player = (Player *)(uintptr_t)(base + (side & 1) * sizeof(Player));
    uint16_t saved_attacked = player->has_attacked;
    player->can_attack = 0;
    if (clear != 0) {
        player->has_attacked = 0;
    }
    for (int32_t place = 0; place < 5; place++) {
        if (CALL(Monster_CanAttack, side, place, 1) != 0) {
            player->can_attack |= (uint16_t)(1u << place);
        }
    }
    player->has_attacked = saved_attacked;
}
