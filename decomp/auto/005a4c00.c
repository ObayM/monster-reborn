#include "../decomp.h"

GAME_FN(0x5a4c00, CDECLCALL, uint32_t, EndPhase_MonsterReincarnation, (uint32_t player)) {
    if (CALL(Player_HasMark, player, 0x58d) != 0) {
        uint32_t id = CALL(Card_FromKind, 0x58d);
        CALL(Effect_Queue, (id & 0xffff) | (player << 0x1f) | 0x84e0000, 0, 0);
        CALL(Player_DropMark, player, 0x58d, 0);
        return 0;
    }
    return 1;
}
