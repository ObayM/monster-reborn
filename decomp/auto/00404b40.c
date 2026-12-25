#include "../types/anim.h"
#include "../types/duel.h"
#include "../types/duel_field.h"

typedef struct {
    uint8_t unknown_00[0x10];
    CardSpot to;                /* 0x10  where the card is going, kept from one step to the next */
    uint16_t unknown_12;
    CardSpot from;              /* 0x14 */
    uint16_t unknown_16;
    uint32_t index;             /* 0x18 */
    uint32_t place;             /* 0x1c */
    SharedRef ref;              /* 0x20 */
} DestroyFrame;

static void DropRef(volatile SharedRef *ref)
{
    SharedRef *next = ref->next;

    if (next == NULL)
        return;
    if (next == (SharedRef *)ref) {
        void *obj = ref->obj;
        if (obj != NULL)
            VCALL(obj, EFFECT_DELETE, 1);
    } else {
        next->prev = ref->prev;
        SharedRef *prev = ref->prev;
        next = ref->next;
        prev->next = next;
    }
}

static void StepOn(void)
{
    uint32_t state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Carries out EVENT_DESTROY: marks the card as gone, moves it to the graveyard or the banished
 * pile and shows the move. Arg2 0x10 means banished, Arg3 bit 0 that it counted as a summon and
 * bit 3 that it may not be brought back. The spot it is moving the card to is kept in the
 * frame's 0x10 slot from one step to the next, the spot it came from in 0x14 */
GAME_FN(0x404b40, CDECLCALL, void, Command_DestroyCard, (void)) {
    DestroyFrame *frame = (DestroyFrame *)guest_frame();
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

    frame->place = place;
    frame->index = index;
    *(uint32_t *)&frame->from = no_revive;

    switch (step) {
    case 0: {
        StepOn();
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
            frame->to.word = (uint16_t)spot_word;

            uint32_t alloc = CALL(Mem_Alloc, 0x104u);
            uint32_t effect = 0u;
            if (alloc != 0u) {
                effect = CALL(BreakEffect_Construct, alloc, id, &frame->to);
            }

            DuelField *screen = DuelField_Instance;
            SharedRef *ref = &frame->ref;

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

            CALL(Vector_InsertEffectRefs, &screen->overlays, screen->overlays.last, 1, ref);

            ref->vtbl = ADDR(EffectRef_Vtable);

            DropRef(ref);
        }

        StepOn();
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

        if (((Card *)card)->owner == player && (int32_t)place < PLACE_SPELL && !to_banished && !no_revive
            && ((uint16_t)CALL(Card_Kind, ((Card *)card)->id) < KIND_INSECT_MONSTER_TOKEN
                || (uint16_t)CALL(Card_Kind, ((Card *)card)->id) > KIND_SLIME_TOKEN))
            PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1 << PLAYER_FLAG_LOST_MONSTER;

        CALL(Card_Copy, &Moving_Card, card);

        {
            uint32_t low = ((index & 0xffu) << 5) | (place & 0x1fu);
            uint32_t bits = (((player & 0xffu) ^ (no_revive & 0xffu)) & 0xffu) & 1u;
            bits ^= no_revive;
            bits &= 0xc001u;

            frame->from.word = (uint16_t)(((low << 1) | bits) & 0xffffu);
        }

        {
            uint32_t defense = CALL(Card_IsInDefense, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)&frame->from;
            frame->from.word =
                (uint16_t)((old14 & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t face_up = CALL(Card_IsFaceUp, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)&frame->from;
            uint32_t word14 = ((face_up << 15) | (old14 & 0x7fffu)) & 0xffffu;
            uint32_t moved = Moving_Card;
            uint32_t old10 = *(volatile uint32_t *)&frame->to;

            frame->from.word = (uint16_t)word14;

            uint32_t to_bits = (((moved >> 12) & 1u) ^ (old10 & 1u));
            to_bits ^= old10;
            to_bits &= 0xc041u;
            to_bits |= (((to_banished != 0u ? 15u : 14u) | 0x20u) << 1);
            frame->to.word = (uint16_t)to_bits;
        }

        {
            uint32_t from = *(volatile uint32_t *)&frame->from & 0xffffu;
            CALL(Card_TakeAway, from & 1u, (from >> 1) & 0x1fu, index);
        }

        {
            uint32_t spot10 = *(volatile uint32_t *)&frame->to;
            uint32_t pile_index = (to_banished == 0u) ? ((spot10 >> 6) & 0xffu) : 0u;
            uint32_t to = spot10 & 0xffffu;
            CALL(Card_PutAt, to & 1u, (to >> 1) & 0x1fu, pile_index, &Moving_Card);
        }

        {
            uint32_t to = *(volatile uint32_t *)&frame->to & 0xffffu;
            uint32_t defense = CALL(Card_IsInDefense,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)&frame->to;
            frame->to.word =
                (uint16_t)((full & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t to = *(volatile uint32_t *)&frame->to & 0xffffu;
            uint32_t face_up = CALL(Card_IsFaceUp,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)&frame->to;
            uint32_t card_id = Moving_Card & 0xfffu;
            uint16_t new10 = (uint16_t)(((face_up << 15) | (full & 0x7fffu)) & 0xffffu);

            frame->to.word = new10;
            CALL(CardAnim_MoveToPlace, card_id,
                       &frame->from,
                       &frame->to);
        }

        StepOn();
        return;
    }

    case 3: {
        if ((just_summoned != 0u) && ((int32_t)(place + index) <= 10)) {
            uint32_t kind = CALL(Card_Kind, Moving_Card & 0xfffu);
            kind &= 0xffffu;
            CALL(Reaction_OnSummon, player, kind);
        }

        StepOn();
        return;
    }

    case 4: {
        DuelField *screen = DuelField_Instance;
        SharedRef *ref = (SharedRef *)screen->overlays.first;

        if (ref != (SharedRef *)screen->overlays.last) {
            do {
                if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                    return;
                ref++;
            } while (ref != (SharedRef *)screen->overlays.last);
            state = Command_State;
        }
        Command_State = state & 0xffffbfff;
        return;
    }

    default:
        return;
    }
}
