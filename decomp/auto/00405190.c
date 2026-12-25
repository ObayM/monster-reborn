#include "../types/duel.h"
#include "../types/std.h"

/* One stage of the battle command that takes a beaten fighter off the table: the explosion
 * effect plays at the fighter's spot, then its card moves to the graveyard or out of the duel. */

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

GAME_FN(0x405190, CDECLCALL, void, Command_DestroyFighter, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *to_spot = frame + 0x10;        /* where the card ends up, kept over the steps */
    uint8_t *from_spot = frame + 0x14;      /* where the fighter stands now */
    uint8_t *ref = frame + 0x18;            /* shared reference holding the explosion effect */

    uint32_t battle = Battle_State;
    uint32_t current = Event_Current;
    uint32_t event_arg2 = Event_Arg2;
    uint32_t is_target = (uint32_t)(GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 1);
    uint32_t event_arg1 = (uint32_t)Event_Arg1;
    uint32_t event_player = (current & 0xffff) >> 15;
    uint32_t to_banished = event_arg2 & 1;
    uint32_t battle_word = battle & 0xffff;
    uint32_t attacker_player = battle_word & 1;

    write_u32(from_spot, event_arg1);

    uint8_t *card_place;
    if (event_player == attacker_player && event_arg1 == ((battle_word >> 8) & 7)) {
        card_place = (uint8_t *)ADDR(Battle_AttackerCard);
    } else {
        card_place = (uint8_t *)ADDR(Battle_TargetCard);
    }

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;
    if (step > 4) {
        return;
    }

    switch (step) {
    case 0: {
        /* the spot the fighter stands on, as the animations take it */
        uint32_t flags = read_u16(card_place + 6);
        uint32_t spot = ((flags << 13) & 0xffffu) | (event_arg1 & 0x1f) | 0x1fe0u;
        spot = (spot << 1) | (event_player & 1);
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
            uint32_t card_id = read_u32(card_place) & 0xfff;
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
        /* count up in bits 7 to 13 of the state while the explosion plays */
        uint32_t counted = state & 0xffffff80u;
        counted += 0x80;
        counted ^= state;
        counted &= 0x3f80;
        uint32_t updated = state ^ counted;
        Command_State = updated;

        if ((updated & 0x3f80) > 0x700) {
            uint32_t advance = (updated + 1) ^ updated;
            advance &= 0x7f;
            updated ^= advance;
            Command_State = updated;
        }
        return;
    }

    case 2: {
        /* mark the card as leaving: bit 22 says whether the attacker or the target goes */
        uint32_t old_word = read_u32(card_place);
        uint32_t new_word = (old_word & 0xffbfffff) | ((is_target & 1) << 22) | 0xa00000;
        write_u32(card_place, new_word);

        if (event_player == ((new_word >> 12) & 1) &&
            (int32_t)event_arg1 < 5 &&
            to_banished == 0) {
            uint32_t kind = CALL(Card_Kind, new_word & 0xfff);
            int set_flag = 0;

            if ((uint16_t)kind < KIND_INSECT_MONSTER_TOKEN) {
                set_flag = 1;
            } else {
                uint32_t card_id = read_u32(card_place) & 0xfff;
                uint32_t kind_again = CALL(Card_Kind, card_id);
                if ((uint16_t)kind_again > KIND_SLIME_TOKEN) {
                    set_flag = 1;
                }
            }

            if (set_flag) {
                uint32_t offset = (event_player & 1) * 0xd44;
                uint8_t *player_state = (uint8_t *)(ADDR(Player_State) + offset);
                uint32_t value = read_u32(player_state);
                write_u32(player_state, value | 0x1000000);
            }
        }

        CALL(Card_Copy, &Moving_Card, card_place);

        uint32_t flags = read_u16(card_place + 6);
        uint32_t spot = ((flags << 13) & 0xffffu) | (read_u32(from_spot) & 0x1f) | 0x1fe0u;
        spot = (spot << 1) | (event_player & 1);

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
        uint32_t moved_id = Moving_Card & 0xfff;
        uint32_t kind = CALL(Card_Kind, moved_id) & 0xffff;
        CALL(Reaction_OnSummon, event_player, kind);

        uint32_t state_now = Command_State;
        uint32_t advance = (state_now + 1) ^ state_now;
        advance &= 0x7f;
        state_now ^= advance;
        Command_State = state_now;
        return;
    }

    case 4: {
        /* wait until every watcher of the duel screen is done, then end the command */
        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t entry = read_u32((uint8_t *)(field + 0x132c));
        uint32_t list_end = read_u32((uint8_t *)(field + 0x1330));

        if (entry != list_end) {
            for (;;) {
                uint32_t watcher = read_u32((uint8_t *)(entry + 4));
                if ((uint8_t)VCALL((void *)watcher, 0x04) != 0) {
                    return;
                }

                list_end = read_u32((uint8_t *)(field + 0x1330));
                entry += 0x10;
                if (entry == list_end) {
                    break;
                }
            }
        }

        uint32_t state_now = Command_State;
        state_now &= 0xffffbfff;
        Command_State = state_now;
        return;
    }
    }
}
