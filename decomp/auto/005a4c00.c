#include "../types/duel.h"

GAME_FN(0x5A4C00, CDECLCALL, uint32_t, EndPhase_MonsterReincarnation, (uint32_t player)) {
    if (CALL(Player_HasMark, player, KIND_MONSTER_REINCARNATION) != 0) {
        uint32_t card_id = CALL(Card_FromKind, KIND_MONSTER_REINCARNATION);
        CALL(Effect_Queue, (card_id & 0xffff) | (player << 0x1f) | 0x84e0000, 0, 0);
        CALL(Player_DropMark, player, KIND_MONSTER_REINCARNATION, 0);
        return 0;
    }
    return 1;
}
