#include "../types/duel.h"

/* Adds a card to a player's hand; tokens are refused and fusion cards go to the fusion pile instead. */
GAME_FN(0x56cef0, CDECLCALL, void, Hand_AddCard, (uint32_t player, uint32_t *card)) {
    uint32_t side = player & 1;
    uint16_t *hand_count = (uint16_t *)(ADDR(Player_HandCount) + side * 0x351 * 4);
    uint32_t count = *(uint8_t *)hand_count;
    uint32_t *slot = (uint32_t *)(ADDR(Player_Hand) + (count + side * 0x351) * 4);
    uint32_t word = *card;
    uint16_t kind, frame;

    if ((word & 0xfff) == 0) return;
    kind = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)word & 0xfff));
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = (uint16_t)CALL(Card_Kind, (uint32_t)((uint16_t)*(uint16_t *)card & 0xfff));
        if (kind <= KIND_SLIME_TOKEN) return;
    }
    frame = (uint16_t)CALL(Card_Frame, (uint32_t)(*(uint16_t *)card & 0xfff));
    if (frame == 2) {
        CALL(Fusion_AddCard, (*card >> 12) & 1, card);
        return;
    }
    CALL(Card_Copy, slot, card);
    {
        uint32_t value = *hand_count;
        uint32_t changed = (value + 1) ^ value;
        changed &= 0xff;
        *hand_count = (uint16_t)(changed ^ value);
    }
}
