#include "../decomp.h"

/* Closes empty slots in a hand by shifting the cards behind them down. The count is
 * reached as a word: the deck count shares it, so it must not be touched */
GAME_FN(0x56d190, CDECLCALL, void, Hand_CloseGaps, (uint32_t player)) {
    uint16_t *hand_count = (uint16_t *)(ADDR(Player_HandCount) + (player & 1) * 0xd44);
    uint32_t *card = (uint32_t *)(ADDR(Player_Hand) + (player & 1) * 0xd44);
    int32_t slot = 0;
    uint32_t word = *hand_count;
    if ((word & 0xff) == 0) return;
    do {
        if ((*card & 0xfff) == 0) {
            word ^= ((word - 1) ^ word) & 0xff;
            *hand_count = (uint16_t)word;
            int32_t move = slot;
            uint32_t *dst = card;
            if (slot < (int32_t)(word & 0xff)) {
                do {
                    CALL(Card_Copy, dst, dst + 1);
                    move++;
                    dst++;
                } while (move < (int32_t)(*(volatile uint8_t *)hand_count));
            }
        } else {
            slot++;
            card++;
        }
        word = *hand_count;
    } while (slot < (int32_t)(word & 0xff));
}
