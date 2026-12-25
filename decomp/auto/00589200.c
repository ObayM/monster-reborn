#include "../cards.h"

/* Change of Heart: the target monster fights for the other side from now on */
GAME_FN(0x589200, CDECLCALL, uint16_t, Run_ChangeOfHeart, (Effect *effect)) {
    uint32_t out;
    uint32_t target, target_player, target_place, kind, effect_id, link;

    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, &out) == 0) return 0;

    target = out;
    target_player = target & 0xff;
    target_place = (target >> 8) & 0xff;

    if (target_player == (uint32_t)(FIELD(uint8_t, effect, 2) & 1u)) return 0;
    if ((*(const uint32_t *)(ADDR(Place_Card) + target_place * 0x90u + (target_player & 1u) * 0xd44u) & 0xfffu) == 0) return 0;
    if (CALL(Effect_GetsPastBigShieldGardna, effect, target_player, target_place) == 0) return 0;

    kind = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, effect, 0)) & 0xffffu;
    CALL(Place_PostMarkDrop, target_player, target_place, kind, 1u);

    link = ((uint32_t)(FIELD(uint8_t, effect, 2) & 1u) << 8) | 3u;
    effect_id = (uint32_t)FIELD(uint16_t, effect, 0);
    CALL(Event_AddLink, target_player, effect_id, target & 0xffffu, link);

    return 0;
}
