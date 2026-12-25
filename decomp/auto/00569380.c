#include "../types/duel.h"

/* copies a deck list onto the table and counts the cards it put there */
static uint32_t Deck_LoadList(uint32_t owner, uint16_t *list, uint16_t *list_count,
                              Card *cards, uint16_t *counts, uint32_t serial)
{
    *counts &= 0x00ff;
    uint16_t *entry = list;
    Card *card = cards;
    for (uint32_t i = 0; (int32_t)i < (int32_t)*list_count; i++) {
        card->id = *entry;
        card->owner = owner;
        if ((int32_t)CALL(Duel_GetVersion) > 1000) {
            card->copy = serial & 0x7f;
            serial++;
        }
        entry++;
        *counts = (uint16_t)(((*counts & 0xff00u) + 0x100u) ^ (*counts & 0xffu));
        card++;
    }
    return serial;
}

/* fills the deck and the fusion deck at the start of a duel */
GAME_FN(0x569380, CDECLCALL, void, Deck_PutAllCards, (uint32_t player)) {
    /* the two players' deck lists sit 0xe2 bytes apart */
    uint32_t list_offset = (player == (~Duel_Seats & 1)) ? 0xe2 : 0;
    uint16_t *main_list = (uint16_t *)(ADDR(Deck_Main) + list_offset);
    uint16_t *fusion_list = (uint16_t *)(ADDR(Deck_Fusion) + list_offset);
    uint16_t *main_count = (uint16_t *)(ADDR(Deck_MainCount) + list_offset);
    uint16_t *fusion_count = (uint16_t *)(ADDR(Deck_FusionCount) + list_offset);

    CALL(MemZero, PLAYERS[player].deck, 0x140);
    uint32_t serial = Deck_LoadList(player & 1, main_list, main_count,
                                    PLAYER_OF(player)->deck, (uint16_t *)&PLAYER_OF(player)->hand_count, 1);
    serial = Deck_LoadList(player & 1, fusion_list, fusion_count,
                           PLAYER_OF(player)->fusion, (uint16_t *)&PLAYER_OF(player)->grave_count, serial);
    PLAYERS[player].unknown2 = (uint16_t)serial;
}
