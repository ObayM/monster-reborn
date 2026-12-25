#include "../types/events.h"

/* Banishes every card of a kind from the deck and the fusion pile. */
GAME_FN(0x579020, CDECLCALL, void, Deck_BanishKind,
        (uint32_t player, uint32_t kind, uint32_t all, uint32_t how)) {
    uint32_t off = (player & 1) * 0xd44;
    uint8_t *base = (uint8_t *)ADDR(Player_HandCount);
    int found = 0;
    int i;

    if ((*(uint16_t *)(base + off) & 0xff00) != 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + off);
        int count = *(uint16_t *)(base + off) >> 8;
        for (i = 0; i < count; i++, card++) {
            uint32_t id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, *card & 0xfff, id) != 0) {
                if (all == 0 && found != 0) break;
                found++;
                uint32_t word = *card;
                uint32_t owner = (word >> 12) & 1;
                uint32_t serial = ((word >> 24) & 0x7f) * 2 + owner;
                uint32_t from = ((serial & 0xff) << 8) | ((player & 1) | (PLACE_DECK << 1));
                CALL(Event_Post, EVENT_MOVE_CARD, from,
                     owner | (PLACE_BANISHED << 1) | 0x100, how != 0);
            }
        }
    }

    if ((*(uint16_t *)(base + off + 2) & 0xff00) != 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Fusion) + off);
        int count = *(uint16_t *)(base + off + 2) >> 8;
        for (i = 0; i < count; i++, card++) {
            uint32_t id = CALL(Card_FromKind, kind);
            if (CALL(Card_SameName, *card & 0xfff, id) != 0) {
                if (all == 0 && found != 0) return;
                found++;
                uint32_t word = *card;
                uint32_t owner = (word >> 12) & 1;
                uint32_t serial = ((word >> 24) & 0x7f) * 2 + owner;
                uint32_t from = ((serial & 0xff) << 8) | ((player & 1) | (PLACE_FUSION << 1));
                CALL(Event_Post, EVENT_MOVE_CARD, from,
                     owner | (PLACE_BANISHED << 1) | 0x100, how != 0);
            }
        }
    }
}
