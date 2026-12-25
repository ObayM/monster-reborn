#include "../types/card_view.h"
#include "../types/duel.h"

/* mixes a spot into a slot: the slot keeps only its place (bits 1 to 5), every other bit comes from
 * the spot, which is also what the helper returns */
static uint16_t Spot_KeepPlace(uint16_t *slot, uint16_t spot)
{
    uint32_t spot_word = (uint32_t)spot;
    uint16_t word = *slot;

    word = (uint16_t)((((uint32_t)word ^ spot_word) & 0x7fffu) ^ spot_word);
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)(uint8_t)spot_word ^ (uint32_t)(uint8_t)word) & 1u)));
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)word ^ spot_word) & 0x4000u)));
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)word ^ spot_word) & 0x3fc0u)));
    *slot = word;

    return (uint16_t)(((((uint32_t)(uint8_t)spot_word ^ (uint32_t)(uint8_t)word) & 0x3eu) ^ (uint32_t)word));
}

/* one step of the animation that carries a card to another place: the first step creates or removes
 * the card view, later steps wait until the move has finished */
GAME_FN(0x40d550, CDECLCALL, uint32_t, CardAnim_StepMoveToPlace, (void))
{
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));
    uint32_t card_id = CardAnim_Arg;
    uint32_t views = Duel_CardViews;
    uint16_t *new_spot = (uint16_t *)((uint8_t *)guest_frame() + 0x12);
    uint16_t *scratch = (uint16_t *)((uint8_t *)guest_frame() + 0x14);

    if ((uint8_t)(state >> 8) != 0) {
        uint32_t moving = CALL(CardViews_AnyCardMoving, views);
        if ((uint8_t)moving == 0) {
            CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
        }
        return moving;
    }

    CardAnim_State = (uint16_t)((state & 0xffu) ^ 0x100u);

    uint32_t from_word = CardAnim_From;
    uint16_t from = (uint16_t)from_word;
    uint32_t from_place = ((uint32_t)from >> 1) & 0x1fu;

    if (from_place >= 0xcu && from_place <= 0xfu) {
        *new_spot = Spot_KeepPlace(scratch, from);
        CALL(CardViews_Create, views, card_id, new_spot);
    } else {
        uint32_t from_player = (uint32_t)from & 1u;
        uint32_t from_index = ((uint32_t)from >> 6) & 0xffu;
        CardView *view = (CardView *)CALL(CardViews_Get, from_player, from_place, from_index);
        if (view == NULL) {
            CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
            return 0;
        }

        from_word = CardAnim_From;
        from = (uint16_t)from_word;
        from_player = (uint32_t)from & 1u;
        from_place = ((uint32_t)from >> 1) & 0x1fu;
        from_index = ((uint32_t)from >> 6) & 0xffu;
        view = (CardView *)CALL(CardViews_Get, from_player, from_place, from_index);
        card_id = view->card;
    }

    uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        uint16_t kind2 = (uint16_t)CALL(Card_Kind, card_id);
        if (kind2 <= KIND_SLIME_TOKEN) {
            uint8_t to_byte = GAME_VAR(uint8_t, ADDR(CardAnim_To));
            uint32_t to_place = ((uint32_t)to_byte >> 1) & 0x1fu;
            if (to_place >= 0xcu && to_place <= 0xfu) {
                from_word = CardAnim_From;
                from = (uint16_t)from_word;
                *new_spot = Spot_KeepPlace(scratch, from);
                return CALL(CardViews_Remove, views, new_spot);
            }
        }
    }

    uint16_t to = CardAnim_To;
    *new_spot = Spot_KeepPlace(scratch, to);

    from_word = CardAnim_From;
    from = (uint16_t)from_word;
    *scratch = Spot_KeepPlace(scratch, from);

    return CALL(CardViews_Transfer, views, scratch, new_spot);
}
