#include "../types/events.h"

/* Destroys the spell or trap this effect targets, turning it up first if it lies face down */
GAME_FN(0x5859e0, CDECLCALL, uint16_t, Run_DestroySpell, (Effect *effect)) {
    if ((*(uint8_t *)&effect->flags & 4) != 0)   /* the effect was negated */
        return 0;

    uint32_t spot = (uint32_t)effect;
    if (CALL(Effect_TargetIsThere, effect, 0, &spot) == 0)
        return 0;

    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;

    uint8_t *cards = (uint8_t *)ADDR(Place_Card);
    uint32_t kind = (uint32_t)(*(uint16_t *)(cards + offset)) & 0xfff;
    if (kind == 0)
        return 0;

    if ((cards[offset + 6] & 2) != 0) {   /* the card lies face up */
        uint32_t type = CALL(Card_Type, kind);
        if ((type & 0xffff) == TYPE_TRAP)
            return 0;
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, kind);
    CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 0xf, 0, 0);
    uint32_t type = CALL(Card_Type, kind);
    if ((type & 0xffff) != TYPE_TRAP) {
        CALL(Place_DestroyBy, effect, player, place);
        return 0;
    }
    CALL(Place_Reveal, player, place, 0);
    return 0;
}
