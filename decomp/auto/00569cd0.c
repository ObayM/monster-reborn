#include "../decomp.h"

/* counts a player's five monster places that hold a face up card of the given kind, standing the given way up */
GAME_FN(0x569cd0, CDECLCALL, int32_t, Field_CountInPosition, (uint32_t player, uint32_t kind, uint32_t defense)) {
    int32_t count = 0;
    uint8_t *rec = (uint8_t *)ADDR(Place_Card) + (player & 1) * 0xd44;
    int32_t places_left = 5;

    do {
        uint32_t card = *(uint32_t *)rec;
        if ((card & 0xfff) != 0) {
            uint16_t flags = *(uint16_t *)(rec + 0x6);
            if ((flags & 2) != 0 && (uint16_t)(flags & 1) == (uint16_t)defense) {
                if ((uint16_t)CALL(Card_Kind, card & 0xfff) == (uint16_t)kind)
                    count = count + 1;
            }
        }
        rec += 0x90;
        places_left = places_left - 1;
    } while (places_left != 0);

    return count;
}
