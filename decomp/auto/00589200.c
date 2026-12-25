#include "../types/duel.h"

/* Change of Heart: the target monster fights for the other side from now on */
GAME_FN(0x589200, CDECLCALL, uint16_t, Run_ChangeOfHeart, (Effect *effect)) {
    uint32_t spot;
    uint32_t target, target_player, target_place, kind, card_id, link;
    if (effect->negated) return 0;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0) return 0;
    target = spot;
    target_player = target & 0xff;
    target_place = (target >> 8) & 0xff;
    if (target_player == (uint32_t)(FIELD(uint8_t, effect, 2) & 1)) return 0;
    if ((*(const uint32_t *)(ADDR(Place_Card) + target_place * 0x90
        + (target_player & 1) * 0xd44) & 0xfff) == 0) return 0;
    if (CALL(Effect_GetsPastBigShieldGardna, effect, target_player, target_place) == 0) return 0;
    kind = CALL(Card_Kind, effect->id) & 0xffff;
    CALL(Place_PostMarkDrop, target_player, target_place, kind, 1);
    link = ((uint32_t)(FIELD(uint8_t, effect, 2) & 1) << 8) | LINK_MARK;
    card_id = effect->id;
    CALL(Event_AddLink, target_player, card_id, target & 0xffff, link);
    return 0;
}
