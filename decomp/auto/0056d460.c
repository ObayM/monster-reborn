#include "../decomp.h"

/* shuffles the hand with a Fisher-Yates pass, unless the other player may see it (0xd44 is one
 * player's whole table, so the two hands sit 0xd44 apart and 0x6cc bytes behind the hand count) */
GAME_FN(0x56d460, CDECLCALL, uint32_t, Hand_Shuffle, (uint32_t player))
{
    if (CALL(Player_HandIsOpen, player) != 0)
        return 0;

    uint32_t side = player & 1u;
    uint8_t count = (&Player_HandCount)[side * 0xd44u];
    if (count < 2)
        return 0;

    uint32_t last = (uint32_t)count - 1u;
    if ((int32_t)last <= 0)
        return 1;

    uint32_t hand_offset = side * 0x351u;   /* the same 0xd44 bytes, in cards */
    uint32_t *hands = &Player_Hand;
    uint32_t *last_card = &hands[hand_offset + last];
    int32_t range = (int32_t)count;
    uint32_t left = last;
    uint32_t swap;

    do {
        int32_t r = (int32_t)CALL(Rand_Range, range);
        uint32_t *picked = &hands[hand_offset + (uint32_t)r];
        CALL(Card_Copy, &swap, picked);
        CALL(Card_Copy, picked, last_card);
        CALL(Card_Copy, last_card, &swap);
        last_card -= 1;
        range -= 1;
        left -= 1;
    } while (left != 0);

    return 1;
}
