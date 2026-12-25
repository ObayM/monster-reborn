#include "../decomp.h"

/* Steps the swap animation: while its high byte is set, wait until no card view is moving; then swap the two spots. */
GAME_FN(0x40d900, CDECLCALL, uint32_t, CardAnim_StepSwap, (void)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));
    void *self = (void *)Duel_CardViews;

    if ((state & 0xff00) != 0) {
        uint32_t moving = CALL(CardViews_AnyCardMoving, self);
        if ((uint8_t)moving == 0)
            CardAnim_State &= 0xfffe;
        return moving;
    }

    CardAnim_State = (uint16_t)((state & 0xff) ^ 0x100);

    uint32_t from = CardAnim_From & 0xffff;
    if (CALL(CardViews_Get, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff) == 0)
        return 0;

    uint32_t to = CardAnim_To;
    if (CALL(CardViews_Get, to & 1, (to >> 1) & 0x1f, (to >> 6) & 0xff) == 0)
        return 0;

    /* CardViews_Swap picks the two spots up as 16-bit words in the frame. Every bit field of both words is
     * written in place, one after another, and the first word starts from whatever the frame slot holds. */
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint16_t *from_slot = (volatile uint16_t *)(frame + 8);
    volatile uint16_t *to_slot = (volatile uint16_t *)(frame + 6);

    uint16_t leftover = ORIG_STACK(uint16_t, 8);
    uint16_t to_word = (uint16_t)to;

    uint16_t word = (uint16_t)(((((uint32_t)(uint16_t)(to_word ^ leftover)) & 0x7fff) ^ (uint32_t)to_word) & 0xffff);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)(uint8_t)to_word ^ (uint32_t)(uint8_t)word) & 1);
    word ^= (uint16_t)(((uint32_t)to_word ^ (uint32_t)word) & 0x4000);
    word ^= (uint16_t)(((uint32_t)to_word ^ (uint32_t)word) & 0x3fc0);
    *from_slot = word;
    uint16_t to_view = word;

    uint32_t from_raw = CardAnim_From;
    uint16_t from_word = (uint16_t)(from_raw & 0xffff);

    uint16_t out_to = (uint16_t)((((uint32_t)(uint8_t)to_word ^ (uint32_t)(uint8_t)to_view) & 0x3e) ^ (uint32_t)to_view);
    *to_slot = out_to;

    word = (uint16_t)(((from_raw ^ (uint32_t)to_view) & 0x7fff) ^ from_raw);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)(uint8_t)from_word ^ (uint32_t)(uint8_t)word) & 1);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)from_word ^ (uint32_t)word) & 0x4000);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)from_word ^ (uint32_t)word) & 0x3fc0);
    *from_slot = word;
    word = (uint16_t)((((uint32_t)(uint8_t)from_word ^ (uint32_t)(uint8_t)word) & 0x3e) ^ (uint32_t)word);
    *from_slot = word;

    return CALL(CardViews_Swap, self, (void *)(frame + 8), (void *)(frame + 6));
}
