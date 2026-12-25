#include "../types/duel.h"

GAME_FN(0x5a4010, CDECLCALL, uint32_t, BattleStep_Close, (uint32_t player)) {
    for (uint32_t p = 0; p < 2; p++) {
        for (uint32_t slot = PLACE_SPELL; slot < PLACE_FIELD; slot++) {
            if ((uint16_t)CALL(Card_Kind, PLACE_OF(p, slot)->card.id) == KIND_FAIRY_BOX)
                CALL(Field_DropLinksTo, p, slot);
        }
    }
    CALL(Player_ChangeFlag, player, PLAYER_FLAG_NO_BATTLE, 1);
    return 1;
}
