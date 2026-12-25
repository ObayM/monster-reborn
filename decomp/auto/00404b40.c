#include "../types/duel.h"
#include "../types/std.h"

/* Carries out EVENT_DESTROY: marks the card as gone, moves it to the graveyard or the banished
 * pile and shows the move. Arg2 0x10 means banished, Arg3 bit 0 that it counted as a summon and
 * bit 3 that it may not be brought back. The spot it is moving the card to is kept in the
 * frame's 0x10 slot from one step to the next, the spot it came from in 0x14 */
GAME_FN(0x404b40, CDECLCALL, void, Command_DestroyCard, (void)) {
    uint8_t *f = (uint8_t *)guest_frame();
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffffu) >> 15;
    uint32_t index = (current >> 16) & 0xffu;
    uint32_t place = (current >> 24) & 0xffu;
    uint32_t to_banished = (GAME_VAR(uint16_t, ADDR(Event_Arg2)) == 0x10u) ? 1u : 0u;
    uint32_t flags = (uint32_t)Event_Arg3;
    uint32_t no_revive = flags & 8u;
    uint32_t just_summoned = flags & 1u;
    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;

    *(uint32_t *)(f + 0x1c) = place;
    *(uint32_t *)(f + 0x18) = index;
    *(uint32_t *)(f + 0x14) = no_revive;

    switch (step) {
    case 0: {
        uint32_t now = Command_State;
        Command_State = now ^ (((now + 1u) ^ now) & 0x7fu);
        return;
    }

    case 1: {
        uint32_t id = CALL(Card_IdAt, player, place, index) & 0xffffu;
        if (id == 0u) {
            Command_State &= 0xffffbfffu;
        } else {
            uint32_t face_up = CALL(Card_IsFaceUp, player, place, index);
            uint32_t defense = CALL(Card_IsInDefense, player, place, index);
            uint32_t pile_index;

            if (place == PLACE_DECK) {
                pile_index = 0u;
            } else if ((int32_t)place >= PLACE_FUSION) {
                pile_index = 1u;
            } else {
                pile_index = index;
            }

            uint32_t position = ((defense & 1u) | (((uint32_t)(uint8_t)face_up << 1) & 0xffu)) & 0xffu;
            uint32_t spot_word = (position << 8) | (pile_index & 0xffu);
            spot_word = (((spot_word << 5) | (place & 0x1fu)) << 1) | (player & 1u);
            *(uint16_t *)(f + 0x10) = (uint16_t)spot_word;

            uint32_t alloc = CALL(Mem_Alloc, 0x104u);
            uint32_t effect = 0u;
            if (alloc != 0u) {
                effect = CALL(BreakEffect_Construct, alloc, id, (uint32_t *)(f + 0x10));
            }

            uint32_t duel = (uint32_t)DuelField_Instance;
            SharedRef *ref = (SharedRef *)(f + 0x20);

            ref->obj = NULL;
            ref->vtbl = ADDR(EffectRef_Vtable);
            ref->prev = NULL;
            ref->next = NULL;

            CALL_THIS(EffectRef_Vtable[1], ref);

            if (effect != 0u) {
                ref->obj = (void *)effect;
                ref->prev = ref;
                ref->next = ref;
            }

            CALL(Vector_InsertEffectRefs, duel + 0x1328u,
                      *(uint32_t *)(duel + 0x1330u), 1u, ref);

            ref->vtbl = ADDR(EffectRef_Vtable);

            /* let the temporary reference go again */
            {
                SharedRef *next = *(SharedRef * volatile *)&ref->next;
                if (next != NULL) {
                    if (next == ref) {
                        void *obj = *(void * volatile *)&ref->obj;
                        if (obj != NULL) {
                            uint32_t vtable = *(uint32_t *)obj;
                            uint32_t destructor = *(uint32_t *)vtable;
                            CALL_THIS(destructor, obj, 1u);
                        }
                    } else {
                        SharedRef *prev = *(SharedRef * volatile *)&ref->prev;
                        next->prev = prev;
                        prev = *(SharedRef * volatile *)&ref->prev;
                        next = *(SharedRef * volatile *)&ref->next;
                        prev->next = next;
                    }
                }
            }
        }

        {
            uint32_t now = Command_State;
            Command_State = now ^ (((now + 1u) ^ now) & 0x7fu);
        }
        return;
    }

    case 2: {
        uint32_t *card = (uint32_t *)CALL(Card_At, player, place, index);
        uint32_t marks = (((just_summoned & 1u) | 2u) << 22);
        uint32_t old_word = *card;
        uint32_t word = (old_word & 0xff9fffffu) | marks;

        *card = word;
        if (no_revive != 0u) {
            word &= 0xffffbfffu;
            *card = word;
        }

        uint32_t live = *card;
        if ((((live >> 12) & 1u) == player) &&
            ((int32_t)place < PLACE_SPELL) &&
            (to_banished == 0u) &&
            (no_revive == 0u)) {
            uint32_t counts = 0u;
            uint32_t kind = CALL(Card_Kind, (*card) & 0xfffu);
            if ((uint16_t)kind < 0x780u) {
                counts = 1u;
            } else {
                kind = CALL(Card_Kind, (*card) & 0xfffu);
                if ((uint16_t)kind > 0x783u) {
                    counts = 1u;
                }
            }

            if (counts != 0u) {
                uint32_t who = player & 1u;
                uint32_t *slot = (uint32_t *)(ADDR(Player_State) + who * 0xd44u);
                *slot = *slot | 0x1000000u;
            }
        }

        CALL(Card_Copy, &Moving_Card, card);

        {
            uint32_t low = ((index & 0xffu) << 5) | (place & 0x1fu);
            uint32_t bits = (((player & 0xffu) ^ (no_revive & 0xffu)) & 0xffu) & 1u;
            bits ^= no_revive;
            bits &= 0xc001u;

            *(uint16_t *)(f + 0x14) = (uint16_t)(((low << 1) | bits) & 0xffffu);
        }

        {
            uint32_t defense = CALL(Card_IsInDefense, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)(f + 0x14);
            *(uint16_t *)(f + 0x14) =
                (uint16_t)((old14 & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t face_up = CALL(Card_IsFaceUp, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)(f + 0x14);
            uint32_t word14 = ((face_up << 15) | (old14 & 0x7fffu)) & 0xffffu;
            uint32_t moved = Moving_Card;
            uint32_t old10 = *(volatile uint32_t *)(f + 0x10);

            *(uint16_t *)(f + 0x14) = (uint16_t)word14;

            uint32_t to_bits = (((moved >> 12) & 1u) ^ (old10 & 1u));
            to_bits ^= old10;
            to_bits &= 0xc041u;
            to_bits |= (((to_banished != 0u ? 15u : 14u) | 0x20u) << 1);
            *(uint16_t *)(f + 0x10) = (uint16_t)to_bits;
        }

        {
            uint32_t from = *(volatile uint32_t *)(f + 0x14) & 0xffffu;
            CALL(Card_TakeAway, from & 1u, (from >> 1) & 0x1fu, index);
        }

        {
            uint32_t spot10 = *(volatile uint32_t *)(f + 0x10);
            uint32_t pile_index = (to_banished == 0u) ? ((spot10 >> 6) & 0xffu) : 0u;
            uint32_t to = spot10 & 0xffffu;
            CALL(Card_PutAt, to & 1u, (to >> 1) & 0x1fu, pile_index, &Moving_Card);
        }

        {
            uint32_t to = *(volatile uint32_t *)(f + 0x10) & 0xffffu;
            uint32_t defense = CALL(Card_IsInDefense,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)(f + 0x10);
            *(uint16_t *)(f + 0x10) =
                (uint16_t)((full & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t to = *(volatile uint32_t *)(f + 0x10) & 0xffffu;
            uint32_t face_up = CALL(Card_IsFaceUp,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)(f + 0x10);
            uint32_t card_id = Moving_Card & 0xfffu;
            uint16_t new10 = (uint16_t)(((face_up << 15) | (full & 0x7fffu)) & 0xffffu);

            *(uint16_t *)(f + 0x10) = new10;
            CALL(CardAnim_MoveToPlace, card_id,
                       (uint32_t *)(f + 0x14),
                       (uint32_t *)(f + 0x10));
        }

        {
            uint32_t now = Command_State;
            Command_State = now ^ (((now + 1u) ^ now) & 0x7fu);
        }
        return;
    }

    case 3: {
        if ((just_summoned != 0u) && ((int32_t)(place + index) <= 10)) {
            uint32_t kind = CALL(Card_Kind, Moving_Card & 0xfffu);
            kind &= 0xffffu;
            CALL(Reaction_OnSummon, player, kind);
        }

        {
            uint32_t now = Command_State;
            Command_State = now ^ (((now + 1u) ^ now) & 0x7fu);
        }
        return;
    }

    case 4: {
        uint32_t duel = (uint32_t)DuelField_Instance;
        uint32_t cur = *(uint32_t *)(duel + 0x132cu);

        if (cur != *(uint32_t *)(duel + 0x1330u)) {
            do {
                uint32_t obj = *(uint32_t *)(cur + 4u);
                uint32_t vtable = *(uint32_t *)obj;
                uint32_t result = CALL_THIS(*(uint32_t *)(vtable + 4u), obj);
                if ((result & 0xffu) != 0u) {
                    return;
                }
                cur += 0x10u;
            } while (cur != *(uint32_t *)(duel + 0x1330u));

            state = Command_State;
        }

        state &= 0xffffbfffu;
        Command_State = state;
        return;
    }

    default:
        return;
    }
}
