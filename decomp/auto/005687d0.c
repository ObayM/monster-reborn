#include "../types/duel.h"

/* the serial number that tells a card word apart: twice the copy number, plus the owner bit */
static uint32_t Card_WordSerial(uint32_t word) {
    return ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
}

/* finds where the card with this serial number lies: the player, where it lies, and in a pile its index.
 * 0x1000 if it is nowhere */
GAME_FN(0x5687d0, CDECLCALL, uint32_t, Card_FindLocation, (int32_t key)) {
    uint32_t serial = (uint32_t)key;
    uint32_t player, place;

    /* the eleven places on the table */
    for (player = 0; player < 2; player++) {
        uint32_t *word = (uint32_t *)(ADDR(Place_Card) + (player & 1) * 0xd44);
        for (place = 0; place <= 10; place++, word += 0x24) {
            uint32_t card = *word;
            if ((card & 0xfff) != 0 && Card_WordSerial(card) == serial)
                return ((place & 0xff) << 8) | (player & 0xff);
        }
    }

    /* the piles, in this order. Player_GraveCount holds the graveyard's count in its low byte and the
     * fusion pile's in its high byte, the high byte over Player_HandCount is the deck's */
    for (player = 0; player < 2; player++) {
        uint32_t base = (player & 1) * 0xd44;
        uint16_t pile_counts = *(uint16_t *)(ADDR(Player_GraveCount) + base);
        uint32_t *word;
        int32_t count, index;

        count = pile_counts & 0xff;
        word = (uint32_t *)(ADDR(Player_Grave) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_GRAVE << 8;

        count = *(uint8_t *)(ADDR(Player_BanishedCount) + base);
        word = (uint32_t *)(ADDR(Player_Banished) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_BANISHED << 8;

        count = (*(uint16_t *)(ADDR(Player_HandCount) + base)) >> 8;
        word = (uint32_t *)(ADDR(Player_Deck) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_DECK << 8;

        count = pile_counts >> 8;
        word = (uint32_t *)(ADDR(Player_Fusion) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_FUSION << 8;
    }

    /* the hands, checked after the piles */
    for (player = 0; player < 2; player++) {
        uint32_t base = (player & 1) * 0xd44;
        int32_t count = *(uint8_t *)(ADDR(Player_HandCount) + base);
        uint32_t *word = (uint32_t *)(ADDR(Player_Hand) + base);
        for (int32_t index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_HAND << 8;
    }

    /* the two copies the fight keeps: the attacker, then its target */
    {
        uint32_t *word = (uint32_t *)ADDR(Battle_AttackerCard);
        uint32_t which = 0;
        while ((int32_t)(uintptr_t)word < ADDR(Battle_TargetCount)) {
            if (Card_WordSerial(*word) == serial) {
                uint32_t state = Battle_State & 0xffff;
                uint32_t spot_player, spot;
                if (which == 0) {
                    spot_player = state & 1;
                    spot = state >> 8;
                } else {
                    spot_player = (state >> 1) & 1;
                    spot = state >> 11;
                }
                spot &= 7;
                return 0xffff0000 | (spot << 8) | spot_player;
            }
            word += 0x24;
            which++;
        }
    }
    return 0x1000;
}
