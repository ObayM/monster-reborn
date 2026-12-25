#include "../types/duel.h"

/* Matter Transporter: banish its target and mark the player that the card comes back, unless it is a token */
GAME_FN(0x58f2d0, CDECLCALL, uint16_t, Run_MatterTransporter, (Effect *effect)) {
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0) return 0;

    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (CALL(Effect_GetsPastBigShieldGardna, effect, player, place) == 0) return 0;

    Place *spot = PLACE_OF(player, place);
    uint32_t word = spot->card.word;
    if (spot->card.id == 0) return word & 0xffff0000u;

    /* the mark's value keeps the card's serial number in the original's stack slot */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = Card_Serial(word);

    if (CALL(Place_BanishBy, effect, player, place, KIND_SILVER_FANG) == 0) return 0;

    uint32_t kind = CALL(Card_Kind, spot->card.id);
    uint32_t last;
    if ((uint16_t)kind < KIND_INSECT_MONSTER_TOKEN) {
        last = kind;
    } else {
        kind = CALL(Card_Kind, spot->card.id);
        if ((uint16_t)kind <= KIND_SLIME_TOKEN) return kind & 0xffff0000u;
        last = kind;
    }

    uint32_t result = CALL(Player_AddMark, effect->player,
                           (last & 0xffff0000u) | effect->id,
                           ((uint32_t)*(uint8_t *)((uint8_t *)guest_frame() + 0x14) << 8) | KIND_THE_SNAKE_HAIR);
    return result & 0xffff0000u;
}
