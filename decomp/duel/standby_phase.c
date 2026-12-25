/* The standby phase, upkeep and more of its cards */
#include "../cards.h"
#include "../types/cursor.h"

/* Blast Sphere's standby effect: it destroys the monster it is attached to along with itself,
 * and that monster's owner takes its attack as damage. */
/* moves the ending counter on to the next entry of the phase's list */
static void BlastSphere_NextEntry(void)
{
    uint32_t state = Duel_ListState;
    uint32_t next = state & 0xff00u;
    next += 0x100u;
    next ^= state;
    next &= 0x7f00u;
    uint16_t old = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(old ^ (uint16_t)next);
}

GAME_FN(0x5a6dc0, CDECLCALL, uint32_t, Standby_BlastSphere, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00u) >= 0x500u)
        return 1;

    uint32_t side = 1 - player;
    uint32_t side_offset = SIDE * (side & 1);

    for (;;) {
        uint32_t state = Duel_ListState;
        uint32_t slot = ((state >> 8) & 0x7f) + PLACE_SPELL;
        uint32_t place_offset = side_offset + slot * sizeof(Place);
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place_offset) & 0xfff;

        if (CALL(Place_HasActive, side, slot, KIND_BLAST_SPHERE)) {
            uint32_t attached = CALL(Place_AttachedTo, side, slot) & 0xffff;
            uint32_t target_player = attached & 0xff;
            uint32_t target_place = attached >> 8 & 0xff;

            if (attached != 0xffff && (GAME_VAR(uint8_t, ADDR(Place_Flags) + place_offset) & 0x3c) == 0) {
                uint32_t entry = CALL(Place_FindLink, target_player, target_place, side, slot);
                uint32_t link_offset = 2 * (entry + 0x48 * target_place + 0x6a2 * (target_player & 1));

                if ((GAME_VAR(uint8_t, ADDR(Place_LinkKind) + link_offset) & 0xf) == LINK_EQUIP) {
                    CALL(Event_ShowEffect, side, card, slot);

                    if (CALL(Monster_IgnoresSpells, target_player, target_place) == 0) {
                        uint32_t attack = CALL(Monster_Attack, target_player, target_place);
                        CALL(Place_Destroy, target_player, target_place, (uint32_t)(target_player != side), card);
                        CALL(Player_TakeDamage, 1 - side, attack);
                    } else {
                        CALL(Place_Destroy, side, slot, 0, card);
                    }

                    BlastSphere_NextEntry();
                    return 0;
                }
            }
        }

        BlastSphere_NextEntry();
        if ((Duel_ListState & 0x7f00u) >= 0x500u)
            return 1;
    }
}

GAME_FN(0x5a6f90, CDECLCALL, uint32_t, Standby_Kiseitai, (uint32_t param_1)) {
    uint32_t g = Duel_ListState;
    if ((g & 0x7f00u) >= 0x500u) return 1u;

    uint32_t side = 1u - param_1;
    uint32_t off = (side & 1u) * 0xd44u;

    for (;;) {
        uint32_t slot = ((g >> 8) & 0x7fu) + 5u;
        uint32_t table_value = FIELD(uint32_t, (void *)ADDR(Place_Card), slot * 0x90u + off) & 0xfffu;

        if (CALL(Place_HasActive, side, slot, 0x492u) != 0u) {
            uint32_t value = CALL(Place_AttachedTo, side, slot) & 0xffffu;
            uint32_t low = value & 0xffu;
            uint32_t high = (value >> 8) & 0xffu;

            if (value != 0xffffu) {
                uint32_t found = CALL(Place_FindLink, low, high, side, slot);
                uint32_t idx = found + high * 0x48u + (low & 1u) * 0x6a2u;
                uint8_t flag = FIELD(uint8_t, (void *)ADDR(Place_LinkKind), idx * 2u);

                if ((flag & 0xfu) == 1u) {
                    CALL(Event_ShowEffect, side, table_value, slot);
                    uint32_t a = CALL(Monster_Attack, low, high);
                    uint32_t b = CALL(Half_RoundUp, a);
                    CALL(Player_GainLife, side, b);

                    uint32_t old = Duel_ListState;
                    uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
                    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)toggle;
                    return 0u;
                }
            }
        }

        uint32_t old = Duel_ListState;
        uint32_t toggle = (((old & 0xff00u) + 0x100u) ^ old) & 0x7f00u;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)toggle;

        g = Duel_ListState;
        if ((g & 0x7f00u) >= 0x500u) return 1u;
    }
}

GAME_FN(0x5a7100, CDECLCALL, uint32_t, Standby_AskSinisterSerpent, (uint32_t player))
{
    uint32_t step = ENDING, *card = (uint32_t *)(ADDR(Player_Grave) + (player & 1) * SIDE);
    if (step > 1 || step == 1 && !ANSWER) return 1;
    int i = (COUNT(player, 6) & 0xff) - 1;
    for (; i >= 0; i--) if (KIND(card[i] & 0xfff) == 0x1da && !CALL(Card_IsProhibited, card[i] & 0xfff, SERIAL(card[i]))) break;
    if (i < 0) return 1;
    if (step) {
        CALL(Event_ShowEffectAt, player, 0xe, card[i] & 0xfff, SERIAL(card[i]));
        CALL(Grave_ToHand, player, card + i);
        ENDING_STEP(ENDING - 1);
        return 0;
    }
    if (COMPUTER(player)) ANSWER = 1;
    else { SHOW_NAME(0x80, 0xd0, CALL(Card_FromKind, 0x1da)); YES_OR_NO(1, 0); }
    ENDING_STEP(ENDING + 1);
    return 0;
}

GAME_FN(0x5a7350, CDECLCALL, int32_t, Standby_RevivalJam, (uint32_t cardId)) {
    int32_t slot = (int32_t)CALL(Player_FindMark, cardId, 0x57d);
    if (slot < 0) {
        return 1;
    }

    uint32_t parity = cardId & 1u;
    uint16_t entry = *(uint16_t *)(ADDR(Player_MarkKind) + (uint32_t)slot * 2u + parity * 0xd44u);

    if ((entry & 0x00f0u) != 0) {
        return 1;
    }

    uint32_t value = (entry >> 8) & 0xffu;

    CALL(Player_DropMark, cardId, 0x57d, 0);

    if (CALL(Player_CanSpecialSummon, cardId) == 0) {
        return 0;
    }
    if (CALL(Field_CountFreeZones, cardId) == 0) {
        return 0;
    }
    if ((int32_t)CALL(Grave_FindCopy, cardId, value) < 0) {
        return 0;
    }

    uint32_t cardEventId = CALL(Card_FromKind, 0x57d);
    CALL(Event_ShowEffectAt, cardId, 0xe, cardEventId, value);

    uint32_t result = CALL(Grave_FindCopy, cardId, value, 1, 1, 0x20, 0xe, cardId);
    uint32_t target = ADDR(Player_Grave) + (result + parity * 0x351u) * 4u;

    CALL(Summon_Special, cardId, target, 1, 1, 0x20, 0xe, cardId);
    return 0;
}

/* Lightforce Sword: on its owner's turn, the card its mark names leaves the banished pile for the hand */
GAME_FN(0x5a7440, CDECLCALL, uint32_t, Standby_LightforceSword, (uint32_t player)) {
    uint32_t side, base, i, kind;
    uint8_t *mark;

    if (CALL(Player_HasMark, player, KIND_LIGHTFORCE_SWORD) == 0)
        return 1;

    side = player & 1;
    base = side * 0xd44;

    if (*(uint16_t *)(ADDR(Player_MarkCount) + base) == 0)
        return 1;

    kind = side;
    mark = (uint8_t *)(ADDR(Player_MarkKind) + base);

    for (i = 0; ; ) {
        uint16_t link = *(uint16_t *)mark;
        /* the card behind the mark lies 0x40 bytes earlier, in the place's link_from */
        kind = (kind & 0xffff0000u) | (uint32_t)*(uint16_t *)(mark - 0x40);
        if ((link & 0xf) == LINK_MARK) {
            kind = CALL(Card_Kind, kind);
            if ((kind & 0xffff) == KIND_LIGHTFORCE_SWORD && (link & 0xf0) == 0) {
                uint32_t serial = (uint32_t)(link >> 8);
                uint32_t where;
                kind = CALL(Card_FindLocation, serial);
                where = kind;
                kind = (where >> 8) & 0xff;
                if (kind == PLACE_BANISHED) {
                    uint32_t card = CALL(Card_FromKind, KIND_LIGHTFORCE_SWORD);
                    uint32_t shown = CALL(Event_ShowCard, player, card);
                    uint32_t from_spot = (serial << 8) | ((where & 1) | PLACE_BANISHED << 1);
                    uint32_t to_spot = ((uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + base) << 8) | ((player & 1) | PLACE_HAND << 1);
                    kind = (shown & 0xffffff00u) | ((player & 1) | PLACE_HAND << 1);
                    kind = CALL(Event_Post, EVENT_MOVE_CARD, from_spot, to_spot, 0);
                }
            }
        }
        i++;
        mark += 2;
        if ((int32_t)i >= (int32_t)*(uint16_t *)(ADDR(Player_MarkCount) + base))
            break;
    }
    return 1;
}

/* In the standby phase, goes over the set spell and trap cards and asks whether the one that may be
 * used now should be turned up */
GAME_FN(0x5a7550, CDECLCALL, uint32_t, Standby_Inspection, (uint32_t player)) {
    uint32_t opponent = 1u - player;
    uint32_t list_state = Duel_ListState;
    uint32_t place = (list_state >> 8) & 0x7f;

    if (place != 0) {
        /* coming back after the question was answered */
        if (Question_Result == 0)
            return 1;

        Card *card = &PLACE_OF(opponent, place)->card;
        uint32_t id = card->id;

        CALL(Event_Post, EVENT_OF(opponent, EVENT_USE_SET_CARD), place, 0, 0);

        CALL(Effect_QueueAlways,
             ((place & 0x1f) | (opponent << 15) | 0x20) << 16 | id, Card_Serial(card->word));
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
        return 0;
    }

    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((list_state & 0x85ff) | 0x0500);

    for (;;) {
        list_state = Duel_ListState;
        if ((list_state & 0x7f00) >= 0xa00)
            return 1;

        place = (list_state >> 8) & 0x7f;
        uint32_t id = PLACE_OF(opponent, place)->card.id;

        if ((uint16_t)CALL(Card_Kind, id) == 0x489 &&
            CALL(Place_CanUseFaceUp, opponent, place, id) != 0) {
            CALL(Question_YesNo, opponent, 0x489);
            return 0;
        }

        list_state = Duel_ListState;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^=
            (uint16_t)((((list_state & 0xff00) + 0x100) ^ list_state) & 0x7f00);
    }
}

/* moves the phase list's cursor (list_step) on by one */
static void AdvanceListStep(void) {
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

/* queues Tidal Dragon's effect for the next of the other side's places that has one ready */
GAME_FN(0x5a76e0, CDECLCALL, uint32_t, Standby_Tidal, (int32_t player)) {
    uint32_t state = Duel_ListState;
    if ((state & 0x7f00) > 0x400)
        return 1;
    uint32_t other = 1 - (uint32_t)player;
    Player *side = PLAYER_OF(other);
    for (;;) {
        uint32_t place = (state >> 8) & 0x7f;
        Place *spot = &side->places[place];
        uint32_t id = spot->card.id;
        if (CALL(Place_HasActive, other, place, KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS)) {
            uint32_t from = (place & 0x1f) | (other << 15) | 0x20;
            CALL(Effect_Queue, from << 16 | (id & 0xffff), Card_Serial(spot->card.word), 0);
            AdvanceListStep();
            return 0;
        }
        AdvanceListStep();
        state = Duel_ListState;
        if ((state & 0x7f00) > 0x400)
            return 1;
    }
}

GAME_FN(0x5a7800, CDECLCALL, uint32_t, Standby_JamBreedingMachine, (uint32_t param_1)) {
    uint32_t dat, c, side, side_off, field, idx, val, id, card;
    uint32_t *slotptr;

    dat = Duel_ListState;
    if ((dat & 0x7f00u) >= 0x500u)
        return 1;

    side = param_1 & 1u;
    side_off = side * 0xd44u;
    slotptr = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
    *slotptr = side_off;

    for (;;) {
        field = (Duel_ListState >> 8) & 0x7fu;
        idx = field + 5u;
        val = FIELD(uint32_t, (uint8_t *)ADDR(Place_Card), side_off + idx * 0x90u) & 0xfffu;

        if (CALL(Place_HasActive, param_1, idx, 0x592) != 0 &&
            CALL(Player_CanSpecialSummonTokens, param_1) != 0 &&
            CALL(Field_CountFreeZones, param_1) != 0) {
            id = CALL(Card_FromKind, 0x783) & 0xfffu;
            card = id | (side << 12);
            *slotptr = card;
            CALL(Event_ShowEffect, param_1, val, idx);
            CALL(Summon_Special, param_1, (uint32_t)slotptr, 1, 0, 1, 0, 0);

            dat = Duel_ListState;
            c = (((dat & 0xff00u) + 0x100u) ^ dat) & 0x7f00u;
            Duel_ListState = dat ^ c;
            return 0;
        }

        dat = Duel_ListState;
        c = (((dat & 0xff00u) + 0x100u) ^ dat) & 0x7f00u;
        Duel_ListState = dat ^ c;
        if ((Duel_ListState & 0x7f00u) >= 0x500u)
            return 1;
    }
}

/* Queues the standby effect of a face-up Jigen Bakudan, stepping the list cursor over the player's monster zones */
GAME_FN(0x5a7940, CDECLCALL, uint32_t, Standby_JigenBakudan, (uint32_t player)) {
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t place = (Duel_ListState >> 8) & 0x7f;
        uint32_t cardAddress = ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44;
        uint32_t card = GAME_VAR(uint32_t, cardAddress) & 0xfff;
        if (CALL(Place_HasActive, player, place, KIND_JIGEN_BAKUDAN)) {
            uint32_t cardNow = GAME_VAR(uint32_t, cardAddress);     /* read again: the check may have moved it */
            uint32_t from = (((place & 0x1f) | (player << 15) | 0x20) << 16) | (card & 0xffff);
            uint32_t serial = ((cardNow >> 12) & 1) + ((cardNow >> 24) & 0x7f) * 2;
            CALL(Effect_Queue, from, serial, 0);
            uint32_t state = Duel_ListState;
            uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)step;
            return 0;
        }
        uint32_t state = Duel_ListState;
        uint32_t step = (((state & 0xff00) + 0x100) ^ state) & 0x7f00;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)step;
    }
    return 1;
}

/* Asks about every set Curse of Fiend in the spell and trap row, one dialog per card */
GAME_FN(0x5a7a50, CDECLCALL, uint32_t, Standby_AskCurseOfFiend, (uint32_t player)) {
    uint8_t buf[256] = {0};

    uint32_t state = Duel_ListState;
    uint32_t place_no = (state >> 8) & 0x7f;
    if (place_no != 0) {
        /* the question was asked before, place_no is the place of the card it was asked about */
        if (Dialog_Answer == 0)
            return 1;
        uint32_t side = player & 1;
        /* PLAYERS[side].places[place_no].card, counted in dwords */
        uint32_t card_offset = place_no * 0x24 + side * 0x351;
        uint32_t id = ((uint32_t *)ADDR(Place_Card))[card_offset] & 0xfff;
        CALL(Event_Post, (player != 0 ? 0x8000u : 0u) | EVENT_USE_SET_CARD, place_no, 0, 0);
        uint32_t card = ((uint32_t *)ADDR(Place_Card))[card_offset];
        CALL(Effect_QueueAlways, (((place_no & 0x1f) | (player << 15)) << 16) | id,
             ((card >> 12) & 1) + (((card >> 24) & 0x7f) << 1));
        state = Duel_ListState;
        Duel_ListState = (state & 0xffff0000u) | (state & 0x80ffu);  /* the step is done, on to the next entry */
        return 0;
    }

    state = Duel_ListState;
    Duel_ListState = (state & 0xffff0000u) | (((state & 0x85ffu) | 0x500u) & 0xffffu);  /* start at place 5 */
    for (;;) {
        state = Duel_ListState;
        if ((state & 0x7f00u) >= 0xa00u)
            return 1;
        place_no = (state >> 8) & 0x7f;
        uint32_t side = player & 1;
        uint32_t card_offset = place_no * 0x24 + side * 0x351;
        uint32_t id = ((uint32_t *)ADDR(Place_Card))[card_offset] & 0xfff;
        uint32_t result = CALL(Card_Kind, id);
        if ((uint16_t)result == KIND_CURSE_OF_FIEND) {
            result = CALL(Place_CanUseSet, player, place_no, id);
            if (result != 0) {
                uint32_t computer_sides = (uint32_t)(Duel_Seats >> 1) & 3u;
                if ((computer_sides >> (player & 31)) & 1u) {
                    Dialog_Answer = 1;
                    return 0;
                }
                uint16_t card = *(uint16_t *)((uint32_t *)ADDR(Place_Card) + card_offset);
                id = card & 0xfff;
                result = CALL(Card_Name, id);
                CALL(Format_ExpandString, buf, STR(0xfa, "Activate the effect of @2%s@0?"), result);
                CALL(Dialog_SetText, buf);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                return 0;
            }
        }
        /* on to the next place, the step field wraps back to 0 past the end of the row */
        state = Duel_ListState;
        uint32_t advanced = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
        Duel_ListState = (state & 0xffff0000u) | ((state ^ advanced) & 0xffffu);
    }
}

/* the card in a player's place */
static Card *card_at(uint32_t player, uint32_t place)
{
    return (Card *)(ADDR(Place_Card) + place * sizeof(Place) + (player & 1) * sizeof(Player));
}

/* DUEL.list_step, read as the whole Duel_ListState */
static uint32_t list_step(void)
{
    return Duel_ListState >> 8 & 0x7f;
}

/* whether DUEL.list_step is past the five monster places */
static uint32_t all_places_asked(void)
{
    return (Duel_ListState & 0x7f00) > 0x400;
}

/* moves DUEL.list_step without touching the rest of the word, state is the word as last read */
static void add_list_step(uint32_t state, int32_t by)
{
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + by * 0x100) ^ state) & 0x7f00);
}

/* asks about every Milla the Temporal Magician in the monster places that can be used */
GAME_FN(0x5a7c50, CDECLCALL, uint32_t, Standby_AskMilla, (uint32_t player)) {
    if (IS_COMPUTER(player)) return 1;

    if (!all_places_asked()) {
        for (;;) {
            uint32_t place = list_step();
            Card *monster = card_at(player, place);
            uint32_t id = monster->id;
            if ((uint16_t)CALL(Card_Kind, id) == KIND_MILLA_THE_TEMPORAL_MAGICIAN
                && CALL(Place_CanUseFaceUp, player, place, id) != 0) {
                uint32_t name = CALL(Card_Name, FIELD(uint16_t, monster, 0) & 0xfff);
                char *text = (char *)(uintptr_t)(guest_frame() + 0x10);
                CALL(Format_ExpandString, text, 0xfa, name);
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                add_list_step(Duel_ListState, 5);
                return 0;
            }
            add_list_step(Duel_ListState, 1);
            if (all_places_asked()) return 1;
        }
    }

    /* while the question is up the step is the place asked about plus 5 */
    uint32_t state = Duel_ListState;
    uint32_t place = (state >> 8 & 0x7f) - 5;
    if (Dialog_Answer != 0) {
        uint32_t card = card_at(player, place)->word;
        uint32_t serial = Card_Serial(card);
        uint32_t from = player << 15 | (place & 0x1f) | 0x20;
        CALL(Effect_QueueAlways, from << 16 | (card & 0xfff), serial);
        state = Duel_ListState;
    }
    add_list_step(state, -4);
    return all_places_asked();
}

/* standby step: ask about activating a Blast Juggler on the field */
GAME_FN(0x5a7e50, CDECLCALL, uint32_t, Standby_AskBlastJuggler, (uint32_t player))
{
    if (COMPUTER(player)) return 1;
    if (ENDING > 4) {
        uint32_t place = ENDING - 5;
        if (ANSWER) {
            uint32_t card = CARD(PLACE(player, place));
            CALL(Effect_QueueAlways, ((place & 0x1f) | player << 15 | 0x20) << 16 | (card & 0xfff), SERIAL(card));
        }
        ENDING_STEP(ENDING - 4);
        return 0;
    }
    for (; ENDING <= 4; ENDING_STEP(ENDING + 1)) {
        uint32_t place = ENDING;
        uint32_t id = ID(PLACE(player, place));
        if (KIND(id) != 0x1a0 || !CALL(Place_CanUseFaceUp, player, place, id)) continue;
        SHOW_NAME(0x100, 0xfa, ID(PLACE(player, place)));
        YES_OR_NO(1, 0);
        ENDING_STEP(ENDING + 5);
        return 0;
    }
    return 1;
}

GAME_FN(0x5a8040, CDECLCALL, uint32_t, Card_UpkeepCost, (uint32_t kind_param))
{
    uint16_t kind = (uint16_t)kind_param;
    switch (kind) {
    case KIND_MIRROR_WALL: return 2000;
    case KIND_MESSENGER_OF_PEACE: return 100;
    case KIND_IMPERIAL_ORDER: return 700;
    case KIND_MASK_OF_BRUTALITY: return 1000;
    case KIND_FAIRY_BOX: return 500;
    default: return 0;
    }
}

/* the start of a turn, one step at a time: what the cards on the table cost or do then. 1 when it's over */
#define UPKEEP Duel_TurnStep   /* the step in the upper half */
#define GO_TO(step) (UPKEEP = (UPKEEP & 0xff) | (step) << 8)
#define NEXT_CARD() ENDING_STEP(ENDING + 1)
#define LIFE(player) COUNT(player, 0)
#define SIDE_BIT(side) ((side) ? 0x8000 : 0)

/* what the cards on the table cost or do at the start of a turn, one step at a time. 1 when it's over */
GAME_FN(0x5a8090, CDECLCALL, uint32_t, StandbyPhase_Run, (void))
{
    char text[0x80], line[0x100];
    uint32_t player = TURN_OF;
    uint32_t skip = PLAYER_OF(player)->places[PLACE_ITSELF].state
        & (1 << PLAYER_FLAG_SKIP_STANDBY | 1 << PLAYER_FLAG_SKIP_TURN);
    switch (UPKEEP >> 8) {
    case 0:
        if (skip) { GO_TO(0xc8); return 0; }
        CALL(Event_Post, SIDE_BIT(player) | EVENT_SHOW_STANDBY_PHASE, 0, 0, 0);
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x8000;
        UPKEEP += 0x100;
        return 0;
    case 1:
        while (GAME_VAR(uint8_t, ADDR(Duel_ListState)) < 0x1b) {
            if (!CALL_CDECL(GAME_VAR(uint32_t, ADDR(StandbyPhase_List) + GAME_VAR(uint8_t, ADDR(Duel_ListState)) * 4), player)) return 0;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
            GAME_VAR(uint8_t, ADDR(Duel_ListState))++;
        }
        GO_TO(0x64);
        return 0;
    case 0x64:
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) &= 0x80ff;
        UPKEEP += 0x100;
        /* fall through */
    case 0x65:
        for (; ENDING < 10; NEXT_CARD()) {
            uint32_t i = ENDING;
            Place *place = PLACE_OF(player, i);
            if (!place->card.id || !place->face_up) continue;
            uint32_t id = place->card.id;
            switch (KIND(id)) {
            case KIND_MIRROR_WALL: case KIND_MESSENGER_OF_PEACE: case KIND_IMPERIAL_ORDER:
            case KIND_MASK_OF_BRUTALITY: case KIND_FAIRY_BOX: {
                uint32_t kind = CALL(Card_Kind, id);
                if (LIFE(player) > (int)CALL(Card_UpkeepCost, kind)) { GO_TO(0x6e); return 0; }
                break;
            }
            case KIND_THE_REGULATION_OF_TRIBE: case KIND_MAJESTIC_MECH_OHKA:
                if ((int)CALL(Field_CountTributes, player, i << 8 | player) > 0) { GO_TO(0x78); return 0; }
                break;
            default:
                continue;
            }
            CALL(Place_Destroy, player, i, 0, id);
        }
        GO_TO(0xc8);
        return 0;
    case 0x6e: {
        uint32_t id = PLACE_OF(player, ENDING)->card.id;
        if (IS_COMPUTER(player)) {
            ANSWER = 1;
            uint32_t kind = KIND(id);
            if (kind == KIND_MIRROR_WALL) ANSWER = LIFE(player) > 6000;
            else if (kind == KIND_IMPERIAL_ORDER) ANSWER = (int)CALL(Cpu_CompareFields, player) <= 0;
        } else {
            CALL(Format_ExpandString, text, 0xe8, CALL(Card_Name, id));
            uint32_t cost = CALL(Card_UpkeepCost, CALL(Card_Kind, id));
            CALL(Format_PercentD, line, text, cost);
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        CALL(Event_ShowEffect, player, id, ENDING);
        UPKEEP += 0x100;
        return 0;
    }
    case 0x6f: {
        uint32_t i = ENDING;
        uint32_t id = PLACE_OF(player, i)->card.id;
        if (ANSWER) CALL(Player_PayLife, player, CALL(Card_UpkeepCost, CALL(Card_Kind, id)));
        else CALL(Place_Destroy, player, i, 0, id);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0x78:
        if (IS_COMPUTER(player)) ANSWER = 0;
        else {
            uint32_t id = PLACE_OF(player, ENDING)->card.id;
            CALL(Format_ExpandString, line, 0xe9, CALL(Card_Name, id));
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        UPKEEP += 0x100;
        return 0;
    case 0x79: {
        if (ANSWER) { UPKEEP += 0x100; return 0; }
        uint32_t i = ENDING;
        CALL(Place_Destroy, player, i, 0, PLACE_OF(player, i)->card.id);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0x7a: {
        if (CANCELLED) { GO_TO(0x78); return 0; }
        if (!CALL(Pick_ClickedOn, 0xf000f0)) return 0;
        uint32_t side = Cursor_Player, place = Cursor_Index + Cursor_Place;
        if (!CALL(Place_CanTribute, player, side, place) || side == player && place == ENDING
            || !CALL(Pick_IsConfirmed)) return 0;
        CALL(Place_Tribute, Cursor_Player, Cursor_Index);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0xc8:
        for (uint32_t i = 0; i < 5; i++) {
            Place *place = PLACE_OF(player, i);
            if (place->card.id && place->face_up && KIND(place->card.id) == KIND_CASTLE_OF_DARK_ILLUSIONS)
                CALL(Standby_CastleOfDarkIllusions, player, i);
        }
        CALL(Field_RunCastleOfDarkIllusions, player);
        for (uint32_t i = 5; i < 10; i++) {
            Place *place = PLACE_OF(player, i);
            if (!place->card.id || !place->face_up) continue;
            uint32_t kind = KIND(place->card.id);
            if (kind == KIND_GERM_INFECTION || kind == KIND_STIM_PACK)
                CALL(Event_Post, SIDE_BIT(player) | EVENT_COUNT_TURNS, i, 1, 0);
        }
        for (uint32_t i = 5; i < 10; i++) {
            uint32_t other = 1 - player;
            Place *place = PLACE_OF(other, i);
            if (!place->card.id || !place->face_up || KIND(place->card.id) != KIND_BLAST_SPHERE) continue;
            uint16_t on = CALL(Place_AttachedTo, other, i);
            if (on == 0xffff) continue;
            uint32_t slot = CALL(Place_FindLink, on & 0xff, on >> 8, other, i);
            if ((FIELD(uint8_t, PLACE(on & 0xff, on >> 8), 0x4c + slot * 2) & 0xf) == LINK_EQUIP)
                CALL(Event_Post, SIDE_BIT(other) | EVENT_COUNT_TURNS, i, 1, 0);
        }
        CALL(Player_ChangeFlag, player, PLAYER_FLAG_SKIP_STANDBY, 0);
        UPKEEP += 0x100;
        return 0;
    }
    return 1;
}
