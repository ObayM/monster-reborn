/* Animated commands: battle cards, normal summons, spells */
#include "../types/anim.h"
#include "../types/battle.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* Takes the attacker's card: shows it move, then drops its links, copies its place into the
 * battle record and clears the place */
GAME_FN(0x405020, CDECLCALL, void, Command_TakeAttacker, (void)) {
    uint32_t state = Command_State & 0x7fu;
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t battle_slot = Event_Arg2 & 0xffffu;
    uint32_t place = Event_Arg1;

    if (state == 0) {
        uint32_t offset = place * 0x90u + player * 0xd44u;
        uint16_t to_spot[2];
        uint16_t from_spot[2];
        /* a stack slot nothing ever wrote: the value is whatever an earlier call left there */
        uint32_t leftover = ORIG_STACK(uint32_t, 0xc);
        uint32_t packed = ((leftover & 0xffc0u) ^ player) | (((place & 0x1fu) | 0x1fe0u) << 1);
        uint32_t flags = *(uint8_t *)(ADDR(Place_Flags) + offset);
        uint32_t place_low = place & 0xffu;
        uint32_t from = (((((flags << 8) | place_low) << 6) | player) & 0xffffu);

        from_spot[0] = (uint16_t)from;
        to_spot[0] = (uint16_t)packed;
        /* keep the place's defense and face-up bits, take the rest from packed */
        to_spot[0] = (uint16_t)((((uint32_t)to_spot[0] ^ (uint32_t)from_spot[0]) & 0x3fffu) ^ (uint32_t)from_spot[0]);

        uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
        CALL(CardAnim_MoveToPlace, card_id, from_spot, to_spot);

        /* NEXT_STEP(), written so Command_State is read only once */
        uint32_t next = Command_State;
        next ^= ((next + 1u) ^ next) & 0x7fu;
        Command_State = next;
    } else if (state == 1) {
        CALL(Place_DropLinks, player, place);

        uint32_t offset = place * 0x90u + player * 0xd44u;
        uint8_t *source = (uint8_t *)(ADDR(Place_Card) + offset);
        uint8_t *target = (uint8_t *)(ADDR(Battle_AttackerCard) + battle_slot * 0x90u);

        CALL(MemCopy, target, source, 0x90);
        CALL(MemZero, source, 0x90);

        Place_Leaving &= ~(1u << (((player << 4) + place) & 0x1fu));
        END_COMMAND();
    }
}

static uint16_t read_u16(const void *p) {
    const uint8_t *b = (const uint8_t *)p;
    return (uint16_t)((uint32_t)b[0] | ((uint32_t)b[1] << 8));
}

static uint32_t read_u32(const void *p) {
    const uint8_t *b = (const uint8_t *)p;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
           ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static void write_u16(void *p, uint16_t v) {
    uint8_t *b = (uint8_t *)p;
    b[0] = (uint8_t)v;
    b[1] = (uint8_t)(v >> 8);
}

static void write_u32(void *p, uint32_t v) {
    uint8_t *b = (uint8_t *)p;
    b[0] = (uint8_t)v;
    b[1] = (uint8_t)(v >> 8);
    b[2] = (uint8_t)(v >> 16);
    b[3] = (uint8_t)(v >> 24);
}

/* what the command keeps on the stack */
typedef struct FighterGoneFrame {
    uint8_t unused[0x10];
    CardSpot to;                /* where the card ends up, kept over the steps */
    uint16_t unused_12;
    uint32_t from;              /* a CardSpot, where the fighter stands now */
    SharedRef ref;              /* holds the explosion effect */
} FighterGoneFrame;

GAME_FN(0x405190, CDECLCALL, void, Command_DestroyFighter, (void)) {
    FighterGoneFrame *frame = (FighterGoneFrame *)(uintptr_t)guest_frame();
    uint8_t *to_spot = (uint8_t *)&frame->to;
    uint8_t *from_spot = (uint8_t *)&frame->from;
    uint8_t *ref = (uint8_t *)&frame->ref;

    uint32_t battle = Battle_State;
    uint32_t current = Event_Current;
    uint32_t arg2 = Event_Arg2;
    uint32_t is_target = (uint32_t)(GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 1);
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t to_banished = arg2 & 1;
    uint32_t battle_word = battle & 0xffff;
    uint32_t attacker_player = battle_word & 1;

    write_u32(from_spot, place);

    uint8_t *fighter_at;
    if (player == attacker_player && place == ((battle_word >> 8) & 7)) {
        fighter_at = (uint8_t *)&BATTLE.attacker_copy;
    } else {
        fighter_at = (uint8_t *)&BATTLE.target_copy;
    }

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;
    if (step > 4) {
        return;
    }

    switch (step) {
    case 0: {
        /* the spot the fighter stands on, as the animations take it */
        uint32_t flags = read_u16(fighter_at + 6);
        uint32_t spot = ((flags << 13) & 0xffffu) | (place & 0x1f) | 0x1fe0u;
        spot = (spot << 1) | (player & 1);
        write_u16(from_spot, (uint16_t)spot);

        uint32_t from_word = read_u32(from_spot);
        uint8_t from_low = (uint8_t)from_word;

        uint32_t spot_word = read_u32(to_spot);
        spot_word ^= from_word;
        spot_word &= 0x7ffe;
        spot_word ^= from_word;
        write_u16(to_spot, (uint16_t)spot_word);
        uint16_t spot16 = (uint16_t)spot_word;

        uint32_t chunk = read_u32(to_spot);
        chunk ^= from_word;
        chunk &= 0x4000;
        spot16 ^= (uint16_t)chunk;
        write_u16(to_spot, spot16);

        uint8_t place_low = to_spot[0] ^ from_low;
        uint32_t place_bits = (uint32_t)place_low & 0x3e;
        spot16 ^= (uint16_t)place_bits;
        write_u16(to_spot, spot16);

        chunk = read_u32(to_spot);
        chunk ^= from_word;
        chunk &= 0x3fc0;
        spot16 ^= (uint16_t)chunk;
        write_u16(to_spot, spot16);

        uint32_t pool = CALL(Mem_Alloc, 0xac);
        uint32_t effect = 0;
        if (pool != 0) {
            uint32_t card_id = read_u32(fighter_at) & 0xfff;
            effect = CALL(ExplosionEffect_Construct, pool, card_id, to_spot);
        }

        /* a shared reference: vtable, object, then next and prev on the ring */
        write_u32(ref + 0x04, 0);
        write_u32(ref + 0x00, ADDR(EffectRef_Vtable));
        write_u32(ref + 0x0c, 0);
        write_u32(ref + 0x08, 0);
        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), ref);

        if (effect != 0) {
            write_u32(ref + 0x04, effect);
            write_u32(ref + 0x0c, (uint32_t)ref);
            write_u32(ref + 0x08, (uint32_t)ref);
        }

        uint32_t effects = (uint32_t)DuelField_Instance + 0x1328;
        uint32_t insert_at = read_u32((uint8_t *)(effects + 8));
        CALL(Vector_InsertEffectRefs, effects, insert_at, 1, ref);

        /* let go of our own reference again: the last one out deletes the effect */
        uint32_t next_link = read_u32(ref + 0x08);
        write_u32(ref + 0x00, ADDR(EffectRef_Vtable));

        if (next_link != 0) {
            if (next_link == (uint32_t)ref) {
                uint32_t object = read_u32(ref + 0x04);
                if (object != 0) {
                    VCALL((void *)object, 0x00, 1);
                }
            } else {
                uint32_t prev = read_u32(ref + 0x0c);
                write_u32((uint8_t *)(next_link + 0x0c), prev);
                prev = read_u32(ref + 0x0c);
                uint32_t next = read_u32(ref + 0x08);
                write_u32((uint8_t *)(prev + 0x08), next);
            }
        }

        uint32_t state_now = Command_State;
        uint32_t advance = (state_now + 1) ^ state_now;
        advance &= 0x7f;
        advance ^= state_now;
        advance &= 0xffffc07f;
        Command_State = advance;
        return;
    }

    case 1: {
        /* bits 7 to 13 count while the explosion plays */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;
        if ((counted & 0x3f80) > 0x700) Command_State = counted ^ (((counted + 1) ^ counted) & 0x7f);
        return;
    }

    case 2: {
        /* mark the card as leaving: bit 22 says whether the attacker or the target goes */
        uint32_t old_word = read_u32(fighter_at);
        uint32_t new_word = (old_word & 0xffbfffff) | ((is_target & 1) << 22) | 0xa00000;
        write_u32(fighter_at, new_word);

        if (player == ((new_word >> 12) & 1) &&
            (int32_t)place < 5 &&
            to_banished == 0) {
            uint32_t kind = CALL(Card_Kind, new_word & 0xfff);
            int set_flag = 0;

            if ((uint16_t)kind < KIND_INSECT_MONSTER_TOKEN) {
                set_flag = 1;
            } else {
                uint32_t card_id = read_u32(fighter_at) & 0xfff;
                uint32_t kind_again = CALL(Card_Kind, card_id);
                if ((uint16_t)kind_again > KIND_SLIME_TOKEN) {
                    set_flag = 1;
                }
            }

            if (set_flag) {
                uint32_t offset = (player & 1) * 0xd44;
                uint8_t *player_state = (uint8_t *)(ADDR(Player_State) + offset);
                uint32_t value = read_u32(player_state);
                write_u32(player_state, value | 0x1000000);
            }
        }

        CALL(Card_Copy, &Moving_Card, fighter_at);

        uint32_t flags = read_u16(fighter_at + 6);
        uint32_t spot = ((flags << 13) & 0xffffu) | (read_u32(from_spot) & 0x1f) | 0x1fe0u;
        spot = (spot << 1) | (player & 1);

        uint8_t old_to_byte = to_spot[0];
        uint32_t moved = Moving_Card;
        uint32_t to_word = moved >> 12;
        to_word ^= (uint32_t)old_to_byte;
        to_word &= 1;

        write_u16(from_spot, (uint16_t)spot);

        uint32_t old_to_word = read_u32(to_spot);
        to_word ^= old_to_word;
        to_word &= 0xc041;

        /* the card goes to its owner's graveyard, or out of the duel */
        uint32_t gone_place = ((uint32_t)(to_banished != 0) + PLACE_GRAVE) & 0x1f;
        gone_place |= 0x20;
        gone_place <<= 1;
        to_word |= gone_place;

        write_u16(to_spot, (uint16_t)to_word);

        uint32_t from_value = read_u32(from_spot) & 0xffff;
        CALL(Card_TakeAway, from_value & 1, (from_value >> 1) & 0x1f, (from_value >> 6) & 0xff);

        uint32_t to_value = read_u32(to_spot) & 0xffff;
        CALL(Card_PutAt, to_value & 1, (to_value >> 1) & 0x1f, (to_value >> 6) & 0xff, &Moving_Card);

        to_value = read_u32(to_spot) & 0xffff;
        uint32_t in_defense = CALL(Card_IsInDefense, to_value & 1, (to_value >> 1) & 0x1f, (to_value >> 6) & 0xff);

        uint32_t before = read_u32(to_spot);
        uint32_t value = ((in_defense & 1) << 14) | (before & 0xbfff);
        write_u16(to_spot, (uint16_t)value);

        to_value = read_u32(to_spot) & 0xffff;
        uint32_t face_up = CALL(Card_IsFaceUp, to_value & 1, (to_value >> 1) & 0x1f, (to_value >> 6) & 0xff);

        before = read_u32(to_spot);
        value = ((face_up & 1) << 15) | (before & 0x7fff);
        write_u16(to_spot, (uint16_t)value);

        uint32_t moved_id = Moving_Card & 0xfff;
        CALL(CardAnim_MoveToPlace, moved_id, from_spot, to_spot);

        uint32_t state_now = Command_State;
        uint32_t advance = (state_now + 1) ^ state_now;
        advance &= 0x7f;
        state_now ^= advance;
        Command_State = state_now;
        return;
    }

    case 3: {
        uint32_t kind = CALL(Card_Kind, Moving_Card & 0xfff) & 0xffff;
        CALL(Reaction_OnSummon, player, kind);
        NEXT_STEP();
        return;
    }

    case 4: {
        DuelField *field = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
            if ((uint8_t)VCALL(ref->obj, EFFECT_IS_BUSY)) return;
        }
        END_COMMAND();
        return;
    }
    }
}

/* Blows a card up, one step of the command at a time: look up its picture, start the explosion, wait, move the
 * card to the graveyard or out of the game, let others react, wait for the effects on screen. */
GAME_FN(0x405620, CDECLCALL, void, Command_BlowUpCard, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t state = Command_State;
    uint32_t event = Event_Current;
    uint32_t player = (event & 0xffff) >> 15;
    uint32_t place = event >> 16;
    uint32_t banish = Event_Arg2 & 1;

    *(uint32_t *)(frame + 0x10) = place;

    switch (state & 0x7f) {
    case 0: {
        uint32_t view = CALL(CardViews_Get, player, place, 0);
        if (view != 0) {
            Event_CardId0 = FIELD(uint32_t, view, 0x10);
        } else {
            Event_CardId0 = 0;
        }
        NEXT_STEP();
        return;
    }
    case 1: {
        uint32_t flags = FIELD(uint8_t, PLACE_OF(player, place), offsetof(Place, flags));
        uint32_t old = *(uint32_t *)(frame + 0x10);
        *(uint16_t *)(frame + 0xc) = (player & 1) | (((flags << 8) | (place & 0xff)) << 6);
        /* the spot at 0xc is copied over the one at 0x10, a few bit fields at a time */
        uint32_t from = *(uint32_t *)(frame + 0xc);
        uint32_t spot = ((old ^ from) & 0x7ffe) ^ from;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint32_t *)(frame + 0x10) ^ from) & 0x4000;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint8_t *)(frame + 0x10) ^ from) & 0x3e;
        *(uint16_t *)(frame + 0x10) = spot;
        spot ^= (*(uint32_t *)(frame + 0x10) ^ from) & 0x3fc0;
        *(uint16_t *)(frame + 0x10) = spot;

        uint32_t pool = CALL(Mem_Alloc, 0xac);
        uint32_t edi1 = 0;
        if (pool != 0) {
            edi1 = CALL(ExplosionEffect_Construct, pool, Event_CardId0, frame + 0x10);
        }
        uint32_t vec = (uint32_t)DuelField_Instance;
        *(uint32_t *)(frame + 0x18) = 0;
        *(uint32_t *)(frame + 0x14) = ADDR(EffectRef_Vtable);
        *(uint32_t *)(frame + 0x20) = 0;
        *(uint32_t *)(frame + 0x1c) = 0;
        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), frame + 0x14);
        if (edi1 != 0) {
            *(uint32_t *)(frame + 0x18) = edi1;
            *(uint32_t *)(frame + 0x20) = (uint32_t)(frame + 0x14);
            *(uint32_t *)(frame + 0x1c) = (uint32_t)(frame + 0x14);
        }
        uint32_t pos = *(uint32_t *)(vec + 0x1330);
        CALL(Vector_InsertEffectRefs, vec + 0x1328, pos, 1, frame + 0x14);
        *(uint32_t *)(frame + 0x14) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, frame + 0x14);
        uint32_t v = Command_State;
        v = (v ^ (((v + 1) ^ v) & 0x7f)) & 0xffffc07f;
        Command_State = v;
        return;
    }
    case 2: {
        /* count up in bits 7 to 13 */
        uint32_t next = state ^ ((((state & ~0x7fu) + 0x80) ^ state) & 0x3f80);
        STATE = next;
        if ((next & 0x3f80) > 0x700) STATE = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 3: {
        CALL(Card_Copy, &Moving_Card, &PLACE_OF(player, place)->card);
        Card card;
        card.word = Moving_Card;
        uint32_t flags = FIELD(uint8_t, PLACE_OF(player, place), offsetof(Place, flags));
        *(uint16_t *)(frame + 0x10) = (player & 1) | ((flags << 8 | *(uint8_t *)(frame + 0x10)) << 6);
        *(uint16_t *)(frame + 0xc) = SPOT(card.owner, PLACE_GRAVE + banish, 1) | 0x8000;
        CALL(CardAnim_MoveToPlace, card.id, frame + 0x10, frame + 0xc);
        NEXT_STEP();
        return;
    }
    case 4: {
        uint32_t kind = CALL(Card_Kind, (state & 0xffff0000) | (uint16_t)Event_CardId0);
        CALL(Reaction_OnSummon, player, (uint16_t)kind);
        NEXT_STEP();
        return;
    }
    case 5: {
        uint8_t *field = (uint8_t *)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        if (ref == FIELD(uint32_t, field, 0x1330)) {
            STATE = state & ~0x4000u;
            return;
        }
        do {
            uint32_t effect = FIELD(uint32_t, ref, 4);
            if ((uint8_t)VCALL(effect, 4)) return;
            ref += 0x10;
        } while (ref != FIELD(uint32_t, field, 0x1330));
        END_COMMAND();
        return;
    }
    default:
        return;
    }
}

/* unpacks the packed summon arguments, then carries out Command_NormalSummon */
GAME_FN(0x405960, CDECLCALL, uint32_t, Command_NormalSummonPacked, (void)) {
    if ((STATE & 0x7f) == 0) {
        uint16_t packed = ARG(2);
        ARG(2) = (uint16_t)((packed & 0x0f) << 8 | (packed & 0xf0) >> 4);
        ARG(3) = (uint16_t)((packed >> 8 & 1) | (packed >> 9 & 1) << 8);
    }
    return CALL(Command_NormalSummon);
}

/* Puts a monster from the hand onto the table, one step of the command at a time:
 * 1 take it out of the hand and put it down, 2 a set card files its flip effect with the duel
 * screen, 3 wait until every effect on the table has finished. The animation spots pack the
 * player in bit 0, the place in bits 1 to 5, an index from bit 6, and face up in bit 15
 * (defense in bit 14). */
GAME_FN(0x4059c0, CDECLCALL, void, Command_NormalSummon, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t card_id = CALL(Card_FromKind, (player << 16) | Event_Arg1);
    uint32_t summon_args = Event_Arg2;
    uint32_t hand_card = summon_args & 0xff;            /* which card of the hand */
    uint32_t slot = (summon_args >> 8) & 0xff;          /* which monster zone */
    uint32_t face_up = (summon_args >> 16) & 0xff;
    uint32_t defense = (summon_args >> 24) & 0xff;
    uint32_t state = Command_State;
    uint32_t player_bit = player & 1;

    switch (state & 0x7f) {
    case 1: {
        uint32_t hand_pos = hand_card + player_bit * 0x351;
        uint32_t spot, from_spot, to_flags;
        uint16_t from, to_spot;
        CALL(Card_Copy, ADDR(Moving_Card), ADDR(Player_Hand) + hand_pos * 4);    /* Moving_Card: the game's scratch card */
        spot = ((hand_card | (face_up << 9)) << 6) | player_bit;
        spot |= PLACE_HAND << 1;
        from = (uint16_t)spot;
        from_spot = from;
        to_flags = (defense & 1) | ((face_up << 1) & 0xff);
        to_spot = (uint16_t)((((to_flags << 8) | slot) << 6) | player_bit);
        CALL(Card_TakeAway, (uint32_t)(from & 1), (uint32_t)((from >> 1) & 0x1f), (uint32_t)((from >> 6) & 0xff));
        CALL(Place_PutMonster, player, slot, ADDR(Moving_Card), defense, face_up);
        CALL(Command_ShowCardMove, card_id, (uint16_t *)&from_spot, (uint16_t *)&to_spot);
        if (face_up != 0) {
            CALL(Place_SetFlag, player, slot, 1, 1);    /* it lies face up */
        }
        state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);     /* NEXT_STEP */
        return;
    }
    case 2:
        /* only a set card: build the flip effect it will get and file it with the duel screen */
        if (face_up == 0) {
            uint32_t set_spot = (uint16_t)(((((defense & 1) << 8) | slot) << 6) | player_bit);
            uint32_t effect = CALL(Mem_Alloc, 0x144);       /* a SetEffect object */
            uint32_t field;
            SharedRef ref;
            if (effect != 0) {
                effect = CALL(SetEffect_Construct, effect, card_id & 0xffff, (uint16_t *)&set_spot);
            } else {
                effect = 0;
            }
            field = (uint32_t)DuelField_Instance;
            ref.obj = NULL;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.prev = NULL;
            ref.next = NULL;
            CALL_THIS(EffectRef_Vtable[1], (uint32_t)&ref);     /* the ref's constructor slot */
            if (effect != 0) {
                ref.obj = (void *)effect;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRef, field + 0x1328, FIELD(uint32_t, field + 0x1328, 8), (uint32_t)&ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, (uint32_t)&ref);
            state = Command_State;
        }
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 0:
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    case 3: {
        /* wait until every effect ref on the duel screen says it is done */
        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t ref = FIELD(uint32_t, field, 0x132c);
        while (ref != FIELD(uint32_t, field, 0x1330)) {
            void *effect = FIELD(void *, ref, 4);
            if ((VCALL(effect, 4) & 0xff) != 0) {
                return;
            }
            ref += 0x10;
        }
        state = Command_State;
        Command_State = state & 0xffffbfff;     /* clear the busy bit: the summon is done */
        return;
    }
    default:
        return;
    }
}

/* unpacks the packed spell arguments, then carries out Command_PlaySpell */
GAME_FN(0x405c60, CDECLCALL, uint32_t, Command_PlaySpellPacked, (void)) {
    if ((STATE & 0x7f) == 0) {
        uint16_t packed = ARG(2);
        uint16_t extra = ARG(3) & 0xff;
        ARG(2) = (uint16_t)((packed & 0x0f) << 8 | (packed & 0xf0) >> 4);
        ARG(3) = (uint16_t)((packed >> 8 & 1) | extra << 8);
    }
    return CALL(Command_PlaySpell);
}

/* Moves Command_State to its next low seven bit step and leaves the other bits alone */
static void AdvanceCommandState(void) {
    uint32_t state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Gives each effect object of the duel field one step; returns 1 as soon as one is still busy */
static int RunFieldEffects(void) {
    uint32_t field = (uint32_t)DuelField_Instance;
    uint32_t ref = FIELD(uint32_t, field, 0x132c);
    uint32_t end = field + 0x1330;

    if (ref != FIELD(uint32_t, field, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, ref, 4);
            uint32_t vtbl = FIELD(uint32_t, obj, 0);
            uint32_t busy = CALL_THIS(FIELD(uint32_t, vtbl, 4), obj);
            if ((busy & 0xff) != 0) return 1;
            ref += 0x10;
        } while (ref != FIELD(uint32_t, end, 0));
    }
    return 0;
}

/* Plays a spell from the hand in steps: announce it, move it onto the field, then wait for the effects */
GAME_FN(0x405cb0, CDECLCALL, void, Command_PlaySpell, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, (uint32_t)(uint16_t)(Event_Current >> 16));
    uint32_t arg = Event_Arg2;
    uint32_t hand_index = arg & 0xff;
    uint32_t zone = (arg >> 8) & 0xff;
    uint32_t face_up = (arg >> 16) & 0xff;
    uint32_t how = arg >> 24;
    uint32_t place_base = PLACE_SPELL;

    if ((int32_t)zone >= PLACE_SPELL) zone -= PLACE_SPELL;
    if ((uint16_t)CALL(Card_Type, id) == TYPE_SPELL &&
        (uint16_t)CALL(Card_SpellIcon, id) == 2) {
        place_base = PLACE_FIELD;
        zone = 0;
    }

    uint32_t step = Command_State & 0x7f;
    if (step > 3) return;
    if (step == 0) {
        if (how == 0) {
            if (face_up == 0) {
                uint32_t kind = CALL(Card_Kind, id);
                CALL(Reaction_OnTurn, player, kind & 0xffff);
            } else {
                uint32_t kind = CALL(Card_Kind, id);
                CALL(Reaction_OnCardActivated, player, kind & 0xffff);
            }
        }
        AdvanceCommandState();
        return;
    }
    if (step == 3) {
        if (RunFieldEffects()) return;
        END_COMMAND();
        return;
    }
    if (step == 2) {
        if (face_up == 0) {
            uint32_t spot = (((zone & 0xff) << 5 | (place_base & 0x1f)) << 1) | (player & 1);
            uint32_t effect;
            uint32_t field;
            SharedRef ref;

            how = (how & 0xffff0000u) | (spot & 0xffff);
            effect = CALL(Mem_Alloc, 0x144);
            if (effect != 0) {
                effect = CALL(SetEffect_Construct, effect, id & 0xffff, (uint32_t)&how);
            }
            field = (uint32_t)DuelField_Instance;
            ref.obj = 0;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.prev = 0;
            ref.next = 0;
            CALL_THIS(EffectRef_Vtable[1], (uint32_t)&ref);
            if (effect != 0) {
                ref.obj = (void *)effect;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRefs, field + 0x1328, FIELD(uint32_t, field + 0x1328, 8), 1,
                (uint32_t)&ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, (uint32_t)&ref);
            AdvanceCommandState();
            return;
        }
        if (how == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            CALL(Reaction_OnCardPlayed, player, kind & 0xffff);
        }
        AdvanceCommandState();
        return;
    }

    /* Move the hand card onto the table */
    {
        uint32_t from, to, place;
        uint32_t from_arg = 0;
        uint16_t to_arg;

        if (RunFieldEffects()) return;
        CALL(Card_Copy, ADDR(Moving_Card), ADDR(Player_Hand) + 4 * (hand_index + (player & 1) * 0x351));
        from = (((hand_index | (face_up << 9)) << 6) | (player & 1) | 0x16) & 0xffff;
        to = (((((zone & 0xff) | (face_up << 9)) << 5) | (place_base & 0x1f)) << 1 | (player & 1)) & 0xffff;
        from_arg = from;
        to_arg = (uint16_t)to;
        CALL(Card_TakeAway, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        place = place_base + zone;
        CALL(Place_PutSpell, player, place, ADDR(Moving_Card), face_up);
        CALL(Command_ShowCardMove, id, (uint32_t)&from_arg, (uint32_t)&to_arg);
        if (how == 0 && face_up != 0) {
            CALL(Place_SetFlag, player, place, PLACE_FLAG_IN_USE, 1);
        }
        AdvanceCommandState();
    }
}
