#include "../types/chain.h"

/* a card from a hand or a pile is destroyed: the table is told, cards that react to that act,
 * and the trigger that lets others answer is posted */
GAME_FN(0x579330, CDECLCALL, uint32_t, Pile_DestroyCard,
        (uint32_t player, uint32_t place, uint32_t index, uint32_t *card, uint32_t cause))
{
    uint32_t card_id;
    int32_t magician_count;
    uint32_t magician_here;
    uint32_t not_token;
    uint32_t kind;

    card_id = (uint32_t)(*(volatile uint16_t *)card) & 0xfffu;

    /* with Dark Magician of Chaos on the table the card never reaches the graveyard */
    magician_count = (int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS);
    magician_here = (magician_count > 0) ? 1u : 0u;

    if (magician_here) {
        not_token = 0u;
    } else {
        uint32_t token_kind = CALL(Card_Kind, card_id) & 0xffffu;
        if (token_kind < KIND_INSECT_MONSTER_TOKEN) {
            not_token = 1u;
        } else {
            token_kind = CALL(Card_Kind, card_id) & 0xffffu;
            not_token = (token_kind <= KIND_SLIME_TOKEN) ? 0u : 1u;
        }
    }

    {
        uint32_t how_left = (cause != 0) ? 3u : 2u;
        uint32_t event_id = ((player != 0) ? 0x8000u : 0u) | 0x79u;
        uint32_t spot = ((place & 0xffu) << 8) | (index & 0xffu);
        uint32_t destination = magician_here ? 0x10u : 1u;
        CALL(Event_Post, event_id, spot, destination, how_left);
    }

    if (not_token) {
        uint32_t word = *(volatile uint32_t *)card;
        CALL(Field_CountCoffinSeller, (word >> 12) & 1u, 1u);
    }

    kind = CALL(Card_Kind, card_id) & 0xffffu;

    if (kind > KIND_SWORD_OF_DEEP_SEATED) {
        if (kind == KIND_BEAST_OF_GILFER) goto maybe_queue;
        if (kind != KIND_DARK_NECROFEAR) goto post_trigger;
        /* Dark Necrofear: when its owner's true copy is destroyed by an effect, it comes back as a mark */
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint32_t owner = (word >> 12) & 1u;
            if (player != owner) goto post_trigger;
            if (!not_token) goto post_trigger;
            if (cause == 0u) goto post_trigger;
            if (CALL(Card_IsProhibited, card_id & 0xffffu, owner + ((word >> 24) & 0x7fu) * 2u) != 0) goto post_trigger;
        }
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint16_t word_low = *(volatile uint16_t *)card;
            uint32_t shown_id = (uint32_t)word_low & 0xfffu;
            uint32_t serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;
            CALL(Event_ShowEffectAt, player, PLACE_GRAVE, shown_id, serial);
        }
        {
            uint32_t word = *(volatile uint32_t *)card;
            uint16_t word_low = *(volatile uint16_t *)card;
            uint32_t shown_id = (uint32_t)word_low & 0xfffu;
            uint32_t mark_value = (((word >> 24) & 0x7fu) * 2u + ((word >> 12) & 1u)) & 0xffu;
            CALL(Player_AddMark, player, shown_id, (mark_value << 8) | LINK_MARK);
        }
        goto post_trigger;
    }

    if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_WINGED_SAGE_FALCOS) goto maybe_queue;

    /* Wulf: only when it is destroyed while it lies in the deck */
    if (kind == KIND_WULF_LIGHTSWORN_BEAST) {
        if (!magician_here && cause != 0u && place == PLACE_DECK) goto queue_effect;
        goto post_trigger;
    }

    if (kind != KIND_TOON_WORLD) goto post_trigger;

    /* Toon World takes every face-up toon on the table with it */
    {
        volatile uint32_t *pass_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x1c);
        volatile uint32_t *flags_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x20);
        uint32_t pass = 0u;
        *pass_slot = 0u;
        for (;;) {
            uint32_t toon_player = (pass == 0u) ? player : (1u - player);
            uint32_t base = (toon_player & 1u) * 0xd44u;
            uint32_t flag_addr = ADDR(Place_Flags) + base + pass * 0x90u;
            int32_t monster;
            *flags_slot = flag_addr;
            for (monster = 0; monster < 5; monster++) {
                uint32_t word_addr = ADDR(Place_Card) + base + (uint32_t)monster * 0x90u;
                uint32_t flagp = *flags_slot;
                uint16_t word_low = *(volatile uint16_t *)(uintptr_t)word_addr;
                uint32_t toon_id = (uint32_t)word_low & 0xfffu;
                if ((*(volatile uint8_t *)(uintptr_t)flagp & 2u) != 0) {
                    if (CALL(Card_IsToon, toon_id) != 0) {
                        uint32_t word = *(volatile uint32_t *)(uintptr_t)word_addr;
                        uint32_t serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;
                        if (CALL(Card_IsProhibited, toon_id, serial) == 0) {
                            CALL(Place_Destroy, toon_player, (uint32_t)monster, cause, 0u);
                        }
                    }
                }
            }
            pass = *pass_slot;
            pass = pass + 1u;
            *pass_slot = pass;
            if (!((int32_t)pass < 2)) break;
        }
    }
    goto post_trigger;

maybe_queue:
    if (magician_here) goto post_trigger;

queue_effect:
    /* the card's own lasting effect answers from the graveyard, packed the way Effect_Queue takes it */
    {
        uint32_t word = *(volatile uint32_t *)card;
        uint32_t packed = ((word & 0xfffff7c9u) << 19) | (card_id & 0xffffu) | 0x3e4e0000u;
        uint32_t serial = ((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u;
        CALL(Effect_Queue, packed, serial, 0u);
    }

post_trigger:
    {
        uint32_t word = *(volatile uint32_t *)card;
        uint32_t serial = (((word >> 12) & 1u) + ((word >> 24) & 0x7fu) * 2u) & 0xffffu;
        uint32_t turn_player = (uint32_t)Duel_Phase & 1u;
        uint32_t by_effect = ((int32_t)cause > 0) ? 1u : 0u;
        return (uint32_t)CALL(Trigger_Post, turn_player, TRIGGER_HAND_TO_GRAVE, serial | (by_effect << 16));
    }
}
