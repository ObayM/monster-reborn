#include "../types/duel.h"

/* Rewrite the links that point at a card so they point at its new place, for when the card moves */
GAME_FN(0x56b360, CDECLCALL, uint32_t, Field_RepointLinks, (uint32_t old_spot, uint32_t new_spot))
{
    uint32_t old_player = old_spot & 0xff;
    uint32_t old_place = (old_spot >> 8) & 0xff;
    uint16_t new_target = (uint16_t)new_spot;
    uint32_t player;

    for (player = 0; player < 2; player++) {
        uint8_t *table = (uint8_t *)ADDR(Place_LinkCount) + (player & 1) * 0xd44;
        uint32_t place;

        for (place = 0; place < 11; place++) {
            uint8_t *link_count = table + place * 0x90;
            uint8_t *card = link_count - 0xa;
            uint32_t count;
            uint32_t i;
            uint8_t *from;

            if ((FIELD(uint32_t, card, 0) & 0xfff) == 0)
                continue;

            count = FIELD(uint16_t, link_count, 0);
            if (count == 0)
                continue;

            i = 0;
            from = link_count + 2;
            do {
                uint16_t target = FIELD(uint16_t, from, 0);
                uint32_t target_player = target & 0xff;
                uint32_t target_place = (target >> 8) & 0xff;
                uint8_t type = FIELD(uint8_t, from, 0x40) & 0x0f;   /* links[i].kind; 6 and 7 are the kinds that follow a card around */

                if ((type == LINK_TARGET || (type > 5 && type <= 7)) &&
                    target_player == old_player && target_place == old_place) {
                    FIELD(uint16_t, from, 0) = new_target;
                }

                i++;
                count = FIELD(uint16_t, link_count, 0);
                from += 2;
            } while ((int32_t)i < (int32_t)count);
        }
    }

    return 2;
}
