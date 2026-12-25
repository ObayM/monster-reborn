#include "../decomp.h"
#include "../cards.h"

/* a card effect with three coin tosses: on two or more tails something happens to the target, then the card itself goes away */
GAME_FN(0x5871a0, CDECLCALL, uint16_t, CoinToss3_5871a0, (uint8_t *link)) {
    uint32_t target, heads = 0;
    int tails = 0;
    if (link[4] & 4 || !CALL(sub_583470, link, 0, &target)) return 0;

    for (int i = 0; i < 3; i++) {
        if (CALL(Rand_Range, 2)) heads |= 1u << i;
        else tails++;
    }
    uint32_t card = FIELD(uint16_t, link, 2);   /* player, then slot */
    CALL(Event_Post_5b9170, (uint16_t)(card << 15) | 0xe1, 0, heads, card >> 1 & 0x1f);
    if (tails > 1) CALL(BitFlag_Test, link, target & 0xff, target >> 8 & 0xff);

    card = FIELD(uint16_t, link, 2);
    uint32_t slot = card >> 1 & 0x1f;
    if (FIELD(uint32_t, PLACE(card, slot), 0) & 0xfff)
        CALL(Event_Post_5b9170, (uint16_t)(card << 15) | 0x94, slot, 0, 0);
    return 0;
}
