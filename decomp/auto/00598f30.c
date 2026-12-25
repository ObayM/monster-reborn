#include "../types/duel.h"

GAME_FN(0x598f30, CDECLCALL, uint32_t, Ritual_HasMonsterInHand, (uint32_t side, uint32_t cardIndex)) {
    Player *player = PLAYER_OF(side);
    uint16_t i = 0;

    if (player->hand_count != 0) {
        do {
            Card *card = &player->hand[i];
            uint16_t kind = (uint16_t)CALL(Card_Kind, card->id);
            uint16_t target = (uint16_t)(*(uint32_t *)(ADDR(Ritual_List) + cardIndex * 4) & 0x1fff);

            if (kind == target && CALL(Card_IsProhibited, card->id, 0xffffffff) == 0) {
                return 1;
            }
            i++;
        } while (i < (uint16_t)player->hand_count);
    }
    return 0;
}
