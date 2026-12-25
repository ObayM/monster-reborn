#include "../types/duel.h"

/* Removes the newest matching card from the graveyard, searching from the top down.
   From a replay the whole card word must match, otherwise the picture may differ */
GAME_FN(0x56c870, CDECLCALL, uint32_t, Grave_RemoveCard, (uint32_t selector, const uint32_t *card_word)) {
    Player *player = PLAYER_OF(selector);
    int32_t index = (int32_t)player->grave_count - 1;
    if (index < 0)
        return 0;
    const uint32_t *slot = &player->grave[index].word;
    for (;;) {
        int match;
        if ((int32_t)CALL(Duel_GetVersion) > 1000)
            match = (*card_word == *slot);
        else
            match = ((*slot ^ *card_word) & 0xfff) == 0;
        if (match)
            return CALL(Grave_RemoveAt, selector, (uint32_t)index);
        index--;
        slot--;
        if (index < 0)
            return 0;
    }
}
