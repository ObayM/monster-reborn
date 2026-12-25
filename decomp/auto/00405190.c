#include "../types/anim.h"
#include "../types/battle.h"
#include "../cards.h"
#include "../types/duel_field.h"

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
