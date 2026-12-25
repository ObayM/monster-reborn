#include "../decomp.h"

/* one step of the summon animation: on the first step the card view is created at the destination,
 * later ones wait until no card is moving any more */
GAME_FN(0x40d840, THISCALL, void, CardAnim_StepSummon, (uint32_t p)) {
    uint32_t views = Duel_CardViews;
    uint16_t state = CardAnim_State;

    if ((state >> 8) == 0) {
        /* a roundabout way over the bits of the destination spot that ends at the same value again */
        uint16_t to, flipped_low, flip_bit0, flipped_mid, flip_bits, bit14, flipped_mid2, flip_bits2, flip_place, spot;
        uint32_t arg;

        CardAnim_State = (state & 0xff) | 0x100;

        to = CardAnim_To;
        flipped_low = (uint16_t)(((to ^ (uint16_t)p) & 0x7fff) ^ to);
        flip_bit0 = (uint16_t)((to ^ flipped_low) & 1);
        flipped_mid = (uint16_t)(flipped_low ^ flip_bit0);
        flip_bits = (uint16_t)(to ^ flipped_mid);
        bit14 = (uint16_t)(flip_bits & 0x4000);
        flipped_mid2 = (uint16_t)(flipped_mid ^ bit14);
        flip_bits2 = (uint16_t)(to ^ flipped_mid2);
        flip_place = (uint16_t)(flipped_mid2 ^ (flip_bits2 & 0x3fc0));
        spot = (uint16_t)(((to ^ flip_place) & 0x3e) ^ flip_place);

        arg = (p & 0xffff0000u) | spot;
        CALL(CardViews_Create, views, CardAnim_Arg, (uint16_t *)&arg);
    } else {
        if ((uint8_t)CALL(CardViews_AnyCardMoving, views) == 0) {
            CardAnim_State &= 0xfffe;
        }
    }
}
