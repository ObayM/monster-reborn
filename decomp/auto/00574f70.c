#include "../types/duel.h"

/* Turns the card in a place over, queueing its flip effect if it has one and may run now */
GAME_FN(0x574f70, CDECLCALL, void, Place_TurnOver,
        (uint32_t player, uint32_t place, uint32_t activate_effect, uint32_t kind))
{
    uint32_t offset = (player & 1u) * 0xd44u + place * 0x90u;
    uint8_t *card_at = (uint8_t *)ADDR(Place_Card) + offset;
    uint32_t card = *(uint16_t *)(card_at) & 0x0fffu;
    uint32_t kind_is_none = (kind == 0u) ? 1u : 0u;
    uint32_t may_flip = 0u;
    uint32_t effect;
    uint32_t flags;
    uint32_t lying;
    uint32_t serial;
    uint16_t target;

    if ((CALL(Card_Type, kind) & 0xffffu) == TYPE_SPELL) {
        if (CALL(Monster_IgnoresSpells, player, place) != 0u)
            return;
    }
    if (card == 0u)
        return;

    flags = *(uint16_t *)(card_at + 6);
    effect = (((place & 0x1fu) | (player << 15) | 0x1620u) << 16) | card;

    /* how the card lies for the queued effect: player, place, face down, defense */
    lying = ((~(uint32_t)(uint8_t)flags) & 2u) | (flags & 1u);
    lying = ((lying << 4) | (place & 0x0fu)) & 0xffu;
    lying = ((lying << 1) | (player & 1u)) & 0xffu;

    target = (uint16_t)((lying << 8) | (player & 0x80ffu));

    {
        uint32_t word = *(uint32_t *)(card_at);
        serial = (((word >> 12) & 1u) + 2u * ((word >> 24) & 0x7fu)) & 0xffu;
    }
    target = (uint16_t)(target ^ (uint16_t)(serial ^ (target & 0xffu)));

    if ((int32_t)place < 5) {
        if (CALL(Card_HasFlipEffect, card, 0) != 0u) {
            if (CALL(Effect_CanQueue, effect, (uint32_t)(target & 0xffu), 0) != 0u)
                may_flip = 1u;
        }
    }

    {
        uint8_t flags_byte = *(uint8_t *)(card_at + 6);
        uint32_t face_down = ((uint32_t)(uint8_t)~flags_byte >> 1) & 1u;
        uint32_t shows_flip = (kind_is_none && may_flip) ? 1u : 0u;
        uint32_t event_number = (player != 0u) ? 0x8080u : 0x80u;   /* EVENT_OF(player, EVENT_TURN_OVER) */
        CALL(Event_Post, event_number, place, face_down, shows_flip);
    }

    if ((int32_t)place >= 5)
        return;

    if ((*(uint8_t *)(card_at + 6) & 2u) == 0u) {
        if (activate_effect == 0u)
            return;
        if (may_flip == 0u)
            return;
        CALL(Effect_Queue, effect, (uint32_t)(target & 0xffu), (uint32_t)target);
    } else {
        uint32_t turn_player = (uint32_t)Duel_Phase & 1u;
        CALL(Trigger_Post, turn_player, 8u, (uint32_t)target);
    }
}
