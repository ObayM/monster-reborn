#include "../types/duel.h"

/* takes one card out of a player's fusion pile and closes the gap behind it */
GAME_FN(0x569200, CDECLCALL, uint32_t, Fusion_RemoveCard, (uint32_t player, Card *card)) {
    uint32_t side = player & 1;
    uint32_t off = side * 0xd44;
    uint32_t i = 0;

    if ((*(uint16_t *)(ADDR(Player_GraveCount) + off) & 0xff00) == 0)
        return 0;

    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        uint32_t word = *(uint32_t *)(ADDR(Player_Fusion) + off + i * 4);
        int match;

        if ((int32_t)version <= 1000)
            match = ((word ^ card->word) & 0xfff) == 0;
        else
            match = word == card->word;

        if (match) {
            uint32_t counts = *(uint16_t *)(ADDR(Player_GraveCount) + off);
            uint32_t after = (counts - 0x100) & 0xffff;

            *(uint16_t *)(ADDR(Player_GraveCount) + off) = (uint16_t)after;

            after >>= 8;
            uint32_t j = i;
            if ((int32_t)j < (int32_t)after) {
                uint32_t spot = ADDR(Player_Fusion) + off + j * 4;
                do {
                    CALL(Card_Copy, spot, spot + 4);
                    j++;
                    spot += 4;
                    after = (*(uint16_t *)(ADDR(Player_GraveCount) + off)) >> 8;
                } while ((int32_t)j < (int32_t)after);
            }
            return 1;
        }

        i++;
        uint32_t count = (*(uint16_t *)(ADDR(Player_GraveCount) + off)) >> 8;
        if ((int32_t)i >= (int32_t)count)
            return 0;
    }
}
