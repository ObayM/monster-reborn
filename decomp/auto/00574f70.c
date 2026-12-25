#include "../types/events.h"

/* Turns the card in a place over, queueing its flip effect if it has one and may run now */
GAME_FN(0x574f70, CDECLCALL, void, Place_TurnOver,
        (uint32_t player, uint32_t place, uint32_t activate_effect, uint32_t kind))
{
    Place *spot = PLACE_OF(player, place);
    uint32_t card = spot->card.id;
    uint32_t may_flip = 0;
    uint32_t effect;
    uint32_t lying;
    uint32_t serial;
    uint16_t target;

    if ((CALL(Card_Type, kind) & 0xffffu) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return;
    if (card == 0)
        return;

    effect = (((place & 0x1fu) | (player << 15) | 0x1620u) << 16) | card;

    /* how the card lies for the queued effect: player, place, face down, defense */
    lying = ((uint32_t)!spot->face_up << 1) | spot->defense;
    lying = ((lying << 4) | (place & 0xfu)) & 0xffu;
    lying = ((lying << 1) | (player & 1u)) & 0xffu;

    target = (uint16_t)((lying << 8) | (player & 0x80ffu));
    serial = Card_Serial(spot->card.word) & 0xffu;
    target = (uint16_t)(target ^ (uint16_t)(serial ^ (target & 0xffu)));

    if ((int32_t)place < 5 && CALL(Card_HasFlipEffect, card, 0) != 0 &&
        CALL(Effect_CanQueue, effect, target & 0xffu, 0) != 0)
        may_flip = 1;

    CALL(Event_Post, EVENT_OF(player, EVENT_TURN_OVER), place, !spot->face_up, kind == 0 && may_flip);

    if ((int32_t)place >= 5)
        return;

    if (!spot->face_up) {
        if (activate_effect == 0 || may_flip == 0)
            return;
        CALL(Effect_Queue, effect, target & 0xffu, target);
    } else {
        CALL(Trigger_Post, Duel_Phase & 1u, 8u, target);
    }
}
