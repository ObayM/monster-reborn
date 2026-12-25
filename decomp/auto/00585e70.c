#include "../types/events.h"

/* turns a face-down card of the other player up and right back down, then marks its effect ready */
GAME_FN(0x585e70, CDECLCALL, uint16_t, Run_Milla, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint8_t *card = (uint8_t *)effect;
    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)   /* the argument's slot gets the result */
        return 0;

    uint32_t spot = (uint32_t)effect;
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t place_offset = place * 0x90 + (player & 1) * 0xd44;

    uint32_t card_id = (uint32_t)(*(uint16_t *)((uint8_t *)ADDR(Place_Card) + place_offset)) & 0xfff;
    if (card_id == 0)
        return 0;
    /* the target belongs to the player who used this effect */
    if (player == (uint32_t)(*(uint8_t *)(card + 2) & 1u))
        return 0;
    if (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + place_offset) & 2u)   /* already face up */
        return 0;

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, card_id);
    CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 15, 0, 0);
    uint32_t revealed = CALL(Place_Reveal, player, place, 0);

    uint32_t from = (uint32_t)*(uint16_t *)(card + 2);
    uint32_t effect_place = ((from & 0xff) >> 1) & 0x1f;
    uint32_t event_arg = ((revealed & 0xffff0000u) | from) << 15 | EVENT_SET_EFFECT_READY;
    uint32_t posted = CALL(Event_Post, event_arg, effect_place, 0, 0);
    return posted & 0xffff0000u;
}
