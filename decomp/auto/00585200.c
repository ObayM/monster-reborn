#include "../types/duel.h"

/* Spellbinding Circle and Shadow Spell */
GAME_FN(0x585200, CDECLCALL, uint16_t, Run_BindTarget, (Effect *effect))
{
    /* Effect_TargetIsThere reports the target's spot back here, so the effect pointer is kept in card */
    Effect *card = effect;
    uint16_t from = card->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;
    uint32_t table = *(uint32_t *)(ADDR(Place_Card) + place * 0x90 + player * 0xd44);

    if ((uint16_t)(table & 0xfff) != *(uint16_t *)card)
        return 0;

    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)
        return 0;

    uint16_t kind = (uint16_t)CALL(Card_Kind, *(uint16_t *)card);
    uint32_t link = (kind == KIND_SHADOW_SPELL) ? LINK_WHILE_OUT : LINK_TARGET;

    from = card->from;
    uint32_t spot = TABLE_SPOT(from & 1, (from >> 1) & 0x1f);
    CALL(Event_AddLink, from & 1, spot, (uint32_t)(uintptr_t)effect, link);

    return 0;
}
