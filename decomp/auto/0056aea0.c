#include "../types/duel.h"

/* counts the turn marks on every card down, and drops the links that have run out */
GAME_FN(0x56aea0, CDECLCALL, void, Field_CountDownMarks, (void)) {
    for (uint32_t player = 0; player < 2; player++) {
        uint32_t side = player & 1;
        int32_t link_base = 0;      /* where this place's links start among Place_LinkKind's entries */
        int32_t place = 0;
        uint8_t *count = (uint8_t *)(ADDR(Place_LinkCount) + side * 3396u);
        do {
            /* the player's own place has no card, but its marks are counted all the same */
            if ((*(uint16_t *)(count - 0xa) & 0xfff) != 0 || link_base == PLACE_ITSELF * 0x48) {
                int32_t index = (int32_t)(uint32_t)*(uint16_t *)count - 1;
                if (index >= 0) {
                    /* side * 1698u: the distance to the other player's links, in entries */
                    uint16_t *link = (uint16_t *)(ADDR(Place_LinkKind)
                        + (uint32_t)(link_base + (int32_t)(side * 1698u) + index) * 2u);
                    do {
                        uint32_t kind = *(uint8_t *)link & 0xf;
                        if (kind == 0) {
                            CALL(Place_RemoveLink, player, (uint32_t)place, (uint32_t)index);
                        } else if (kind == LINK_MARK || kind == LINK_STATS_MARK) {
                            uint32_t word = *link;
                            uint32_t turns = (word >> 4) & 0xf;
                            if (turns == 0) {
                                CALL(Place_RemoveLink, player, (uint32_t)place, (uint32_t)index);
                            } else {
                                *link = (uint16_t)(((turns + 0xfff) << 4) | (word & 0xff0f));
                            }
                        }
                        index--;
                        link--;
                    } while (index >= 0);
                }
            }
            link_base += 0x48;
            place++;
            count += 0x90;
        } while (link_base <= 0x318);
    }
}
