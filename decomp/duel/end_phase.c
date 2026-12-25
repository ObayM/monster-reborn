/* What cards do when a turn ends */
#include "../cards.h"
#include "../types/chain.h"

/* finds the first working face-up copy on the monster zones and queues its end phase effect */
GAME_FN(0x5a4370, CDECLCALL, uint32_t, EndPhase_SkullArchfiend, (uint32_t player))
{
    while (ENDING < 5) {
        uint32_t place = ENDING;
        uint32_t id = ID(PLACE(player, place));
        uint32_t found = CALL(Place_HasActive, player, place, 0x228);
        if (found)
            CALL(Effect_Queue, (player << 15 | 0x820 | place) << 16 | id, SERIAL(CARD(PLACE(player, place))), 0);
        ENDING_STEP(ENDING + 1);
        if (found)
            return 0;
    }
    return 1;
}

/* Puts one active Susa Soldier of this player back into its owner's hand, 1 when none is left. */
/* steps the phase's list on to its next entry: bits 8 to 14 count up and wrap round */
static void ListState_Next(void) {
    uint32_t state = Duel_ListState;
    uint32_t next = ((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)next;
}

GAME_FN(0x5a4480, CDECLCALL, uint32_t, EndPhase_SusaSoldier, (uint32_t player)) {
    uint32_t state = Duel_ListState;
    while ((state & 0x7f00) <= 0x400) {
        uint32_t place = (state >> 8) & 0x7f;
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place * 0x90 + (player & 1) * 0xd44) & 0xfff;
        if (CALL(Place_HasActive, player, place, KIND_SUSA_SOLDIER)) {
            CALL(Event_ShowEffect, player, card, place);
            CALL(Place_ReturnToHand, player, place, 0, 0);
            ListState_Next();
            return 0;
        }
        ListState_Next();
        state = Duel_ListState;
    }
    return 1;
}

/* Infinite Dismissal: at the end of the turn it destroys every face up monster of level 3 or less that was normal summoned this turn. */
GAME_FN(0x5a4560, CDECLCALL, uint32_t, EndPhase_InfiniteDismissal, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) != 0)
        return 1;
    if (CALL(Field_CountActiveBoth, KIND_INFINITE_DISMISSAL) == 0)
        return 1;

    /* one bit per monster place, 16 bits per player: the places to destroy */
    uint32_t mask = 0;
    for (uint32_t side = 0, bit = 0; bit < 0x20; side++, bit += 0x10) {
        /* the five monster places of this player, walked by bytes so the place size stays explicit */
        uint8_t *place_ptr = (uint8_t *)ADDR(Place_Card) + (side & 1) * 0xd44;
        for (int place = 0; place < 5; place++, place_ptr += 0x90) {
            if ((*(uint32_t *)place_ptr & 0xfff) == 0)
                continue;
            if ((place_ptr[6] & 2) == 0)            /* face up */
                continue;
            uint16_t level = (uint16_t)CALL(Card_Level, (uint32_t)*(uint16_t *)place_ptr & 0xfff);
            if (level > 3)
                continue;
            if ((*(uint32_t *)(place_ptr + 0x8c) & 0x10000) == 0)   /* normal summoned */
                continue;
            mask |= 1u << ((uint32_t)place + bit);
        }
    }
    if (mask == 0)
        return 1;

    /* the card of the player who doesn't own this turn's end destroys, otherwise the other one's does */
    uint32_t who = 1 - player;
    if (CALL(Field_CountActive, who, KIND_INFINITE_DISMISSAL) == 0)
        who = player;
    CALL(Event_Post, EVENT_OF(who, EVENT_SHOW_WORKING), KIND_INFINITE_DISMISSAL, 1, 0);
    uint32_t card = CALL(Card_FromKind, KIND_INFINITE_DISMISSAL) & 0xffff;
    CALL(Field_Destroy, who, card, mask);

    /* step the phase's list on to its next entry, bits 8 to 14 counting up and wrapping round */
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    return 0;
}

/* End of turn: a face-up Fang of Critias puts its lasting mark on itself once enough turns have passed */
GAME_FN(0x5a46b0, CDECLCALL, uint32_t, EndPhase_FangOfCritias, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) > 0x400)
        return 1;
    do {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t id = place->card.id;
        if (id != 0 && place->face_up && (uint16_t)CALL(Card_Kind, id) == KIND_THE_FANG_OF_CRITIAS) {
            int32_t mark = (int32_t)CALL(Place_FindMark, player, slot, KIND_THE_FANG_OF_CRITIAS);
            if (mark >= 0) {
                uint32_t value = place->links[mark].value;
                if ((value & 1) == 0 && (int32_t)Duel_Turn > (int32_t)(value >> 1)) {
                    if (CALL(Card_IsProhibited, id, Card_Serial(place->card.word)) == 0)
                        CALL(Event_ShowEffect, player, id, slot);
                    CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), (mark & 0xff) << 8 | (slot & 0xff),
                         CALL(Card_FromKind, KIND_THE_FANG_OF_CRITIAS), KIND_DESPAIR_FROM_THE_DARK);
                    uint32_t state = Duel_ListState;
                    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
                    return 0;
                }
            }
        }
        uint32_t state = Duel_ListState;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    } while ((Duel_ListState & 0x7f00) <= 0x400);
    return 1;
}

/* steps the phase list on to its next entry, keeping the rest of the word */
static void List_NextStep(void) {
    uint32_t state = Duel_ListState;
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
}

/* queues Destiny Board's effect if it lies face up in the other player's spell and trap zone */
GAME_FN(0x5a4860, CDECLCALL, uint32_t, EndPhase_DestinyBoard, (int32_t player)) {
    uint32_t opponent = 1 - (uint32_t)player;
    while ((Duel_ListState & 0x7f00) < 0x500) {
        uint32_t slot = PLACE_SPELL + ((Duel_ListState >> 8) & 0x7f);
        Place *place = PLACE_OF(opponent, slot);
        uint32_t id = place->card.id;
        if (CALL(Place_HasActive, opponent, slot, KIND_DESTINY_BOARD) && (int32_t)CALL(Field_FindFreeSpellZone, opponent) >= 0) {
            CALL(Effect_Queue, ((slot & 0x1f) | (opponent << 15) | 0x820) << 16 | id,
                 Card_Serial(place->card.word), 0);
            List_NextStep();
            return 0;
        }
        List_NextStep();
    }
    return 1;
}

/* queues Tempest's effect if it lies face up in the other player's monster zone */
GAME_FN(0x5a4990, CDECLCALL, uint32_t, EndPhase_Tempest, (int32_t player)) {
    uint32_t opponent = 1 - (uint32_t)player;
    while ((Duel_ListState & 0x7f00) <= 0x400) {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(opponent, slot);
        uint32_t id = place->card.id;
        if (CALL(Place_HasActive, opponent, slot, KIND_TEMPEST_DRAGON_RULER_OF_STORMS)) {
            CALL(Effect_Queue, ((slot & 0x1f) | (opponent << 15) | 0x820) << 16 | id,
                 Card_Serial(place->card.word), 0);
            List_NextStep();
            return 0;
        }
        List_NextStep();
    }
    return 1;
}

GAME_FN(0x5A4AB0, CDECLCALL, uint32_t, EndPhase_InsectQueen, (uint32_t player)) {
    uint32_t list_state = Duel_ListState;
    if ((list_state & 0x7f00) >= 0xa00) {
        return 1;
    }
    for (;;) {
        uint32_t entry = (list_state >> 8) & 0x7f;
        uint32_t place = entry % 5;
        uint32_t player_to_check = (entry / 5) ^ player;
        uint32_t candidate = PLACE_OF(player_to_check, place)->card.id;
        uint32_t can_summon = 0;
        if (CALL(Place_HasActive, player_to_check, place, KIND_INSECT_QUEEN) != 0 &&
                CALL(Place_HasMark, player_to_check, place, KIND_INSECT_QUEEN) != 0) {
            int32_t free_zone = (int32_t)CALL(Field_FindFreeZone, player_to_check);
            if (free_zone >= 0 && CALL(Player_CanSpecialSummon, player_to_check) != 0) {
                can_summon = 1;
            }
        }
        if (can_summon) {
            uint32_t card_id = CALL(Card_FromKind, KIND_INSECT_MONSTER_TOKEN);
            uint32_t slot_value = (card_id & 0xfff) | ((player_to_check & 1) << 12);
            /* the original reuses its incoming argument slot as the buffer passed below */
            uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x14);
            *slot = slot_value;
            CALL(Event_ShowEffect, player_to_check, candidate, place);
            CALL(Summon_Special, player_to_check, slot, 1, 0, 1, 0, 0);
            CALL(Place_PostMarkDrop, player_to_check, place, KIND_INSECT_QUEEN, 0);
            return 0;
        }
        uint32_t current = Duel_ListState;
        uint32_t increment = (((current & 0xff00) + 0x100) ^ current) & 0x7f00;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)((uint16_t)current ^ (uint16_t)increment);
        list_state = Duel_ListState;
        if ((list_state & 0x7f00) >= 0xa00) {
            return 1;
        }
    }
}

GAME_FN(0x5A4C00, CDECLCALL, uint32_t, EndPhase_MonsterReincarnation, (uint32_t player)) {
    if (CALL(Player_HasMark, player, KIND_MONSTER_REINCARNATION) != 0) {
        uint32_t card_id = CALL(Card_FromKind, KIND_MONSTER_REINCARNATION);
        CALL(Effect_Queue, (card_id & 0xffff) | (player << 0x1f) | 0x84e0000, 0, 0);
        CALL(Player_DropMark, player, KIND_MONSTER_REINCARNATION, 0);
        return 0;
    }
    return 1;
}

/* End phase part of Graverobber: every card it took is shown and leaves the table */
GAME_FN(0x5a4c60, CDECLCALL, uint32_t, EndPhase_Graverobber, (uint32_t first_player)) {
    uint32_t list_state = Duel_ListState;
    if ((list_state & 0x7f00) >= 0x200)
        return 1;
    for (;;) {
        /* the list runs once per player: one step each, the step says which one */
        uint32_t player = ((list_state >> 8) & 0x7f) ^ first_player;
        if (CALL(Player_HasMark, player, KIND_GRAVEROBBER) == 0) {
            uint32_t state = Duel_ListState;
            uint32_t advance = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
            Duel_ListState = (state & 0xffff0000u) | ((state ^ advance) & 0xffffu);
            list_state = Duel_ListState;
            if ((list_state & 0x7f00) >= 0x200)
                return 1;
            continue;
        }

        uint32_t base = (player & 1) * 0xd44u;

        /* every card of the hand that Graverobber took is shown and discarded */
        int32_t index = (int32_t)*(uint8_t *)(ADDR(Player_HandCount) + base) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Hand) + base) + (uint32_t)index * 4;
            do {
                uint32_t word = *(uint32_t *)card;
                uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
                if (CALL(Player_FindStolenCard, player, serial) != 0) {
                    uint32_t card_id = CALL(Card_FromKind, KIND_GRAVEROBBER);
                    CALL(Event_ShowCard, player, card_id);
                    CALL(Hand_Discard, player, (uint32_t)index, 0);
                }
                index--;
                card -= 4;
            } while (index >= 0);
        }

        /* every face down spell or trap it took is shown and goes to the graveyard */
        {
            uint8_t *card = (uint8_t *)(ADDR(SpellPlace_Card) + base);
            int32_t place = 5;
            do {
                uint32_t word = *(uint32_t *)card;
                if ((word & 0xfff) != 0 && (card[6] & 2) == 0) {
                    uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
                    if (CALL(Player_FindStolenCard, player, serial) != 0) {
                        uint32_t card_id = CALL(Card_FromKind, KIND_GRAVEROBBER);
                        CALL(Event_ShowCard, player, card_id);
                        uint32_t grave_id = CALL(Card_FromKind, KIND_GRAVEROBBER) & 0xffff;
                        CALL(Place_SendToGrave, player, (uint32_t)place, 0, grave_id);
                    }
                }
                place++;
                card += 0x90;
            } while (place <= 10);
        }

        {
            uint32_t state = Duel_ListState;
            uint32_t advance = (((state & 0xff00u) + 0x100u) ^ state) & 0x7f00u;
            Duel_ListState = (state & 0xffff0000u) | ((state ^ advance) & 0xffffu);
        }
        return 0;
    }
}

GAME_FN(0x5a4e00, CDECLCALL, uint32_t, EndPhase_DarkNecrofear, (uint32_t player)) {
    uint32_t g = Duel_ListState;
    if ((g & 0x7f00u) >= 0x200u)
        return 1;

    for (;;) {
        uint32_t esi = ((g >> 8) & 0x7fu) ^ player;
        int32_t slot = (int32_t)CALL(Place_FindMark, esi, 0xbu, 0x5eau);

        if (slot >= 0) {
            uint32_t marked_card = *(const uint8_t *)(ADDR(Player_MarkValue)
                                                + (uint32_t)slot * 2u
                                                + (esi & 1u) * 0xd44u);
            uint32_t r = CALL(Card_FindLocation, marked_card);

            if (((r >> 8) & 0xffu) == 0xeu) {
                uint32_t id = CALL(Card_FromKind, 0x5eau);
                uint32_t composed = (id & 0xffffu)
                                  | ((esi & 1u) << 31)
                                  | 0x084e0000u;
                CALL(Effect_Queue, composed, marked_card, 0u);
            }

            CALL(Player_DropMark, esi, 0x5eau, 0u);
            return 0;
        }

        uint32_t cur = Duel_ListState;
        uint32_t dx = ((cur & 0xff00u) + 0x100u) ^ cur;
        dx &= 0x7f00u;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)dx;

        g = Duel_ListState;
        if ((g & 0x7f00u) >= 0x200u)
            return 1;
    }
}

/* Last Will, Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
/* adds to DUEL.list_step, given as bits 8 to 14 of the word */
static void add_list_step(uint32_t by)
{
    uint32_t word = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(word ^ ((((word & 0xff00) + by) ^ word) & 0x7f00));
}

/* Last Will, Lady Panther, Crimson Sentry, Emperor Sem and The Forgiving Maiden */
GAME_FN(0x5a4f00, CDECLCALL, uint32_t, EndPhase_AskSearchCards, (uint32_t player))
{
    char text[256] = {0};
    uint32_t count = EndPhase_SearchCardCount;
    uint32_t index = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;

    if ((int32_t)index >= (int32_t)count) {
        uint32_t rel = index - count;
        uint32_t kind = *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCards) + rel * 6);
        if (Dialog_Answer != 0) {
            uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
            CALL(Effect_Queue, id | player << 31 | 0x085f0000, 0, 0);
        } else {
            CALL(Player_DropMark, player, kind, 0);
            add_list_step(0x100);
        }
        {
            uint32_t cards = EndPhase_SearchCardCount;
            uint32_t w = GAME_VAR(uint16_t, ADDR(Duel_ListState));
            uint32_t t = (((w & 0xff00) - (cards << 8)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(w ^ t);
            uint32_t left_at = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;
            return (uint32_t)((int32_t)left_at >= (int32_t)cards);
        }
    }

    for (;;) {
        uint32_t kind = *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCards) + index * 6);
        uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
        if (CALL(Effect_CanQueue, id | player << 31 | 0x085f0000, 0, 0) != 0) {
            if (IS_COMPUTER(player) || *(uint16_t *)(uintptr_t)(ADDR(EndPhase_SearchCardTable) + index * 6) == 0) {
                Dialog_Answer = 1;
            } else {
                CALL(Format_ExpandString, text, 0xfa, CALL(Card_Name, id));
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, 1, 0);
            }
            uint32_t w = GAME_VAR(uint16_t, ADDR(Duel_ListState));
            uint32_t cards = EndPhase_SearchCardCount;
            uint32_t t = (((cards << 8) + (w & 0xff00)) ^ w) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(w ^ t);
            return 0;
        }
        add_list_step(0x100);
        count = EndPhase_SearchCardCount;
        index = ((uint32_t)GAME_VAR(uint16_t, ADDR(Duel_ListState)) >> 8) & 0x7f;
        if ((int32_t)index >= (int32_t)count)
            return 1;
    }
}

/* DUEL.list_entry, list_step and skip_main2 as the one word they make */
#define LIST_WORD ((uint16_t *)ADDR(Duel_ListState))

/* DUEL.turn_substep is the high byte of Duel_TurnStep, both are written as one word */
static void set_substep(uint32_t substep)
{
    Duel_TurnStep = (uint16_t)((Duel_TurnStep & 0xff) | substep << 8);
}

static uint16_t substep_after(uint16_t step)
{
    return (uint16_t)(((step & 0xff00) + 0x100) ^ (step & 0xff));
}

static void next_substep(void)
{
    Duel_TurnStep = substep_after(Duel_TurnStep);
}

/* on to the list's entry 5, the first spell place. Both words are read before either is written */
static void next_substep_at_spells(void)
{
    uint16_t step = substep_after(Duel_TurnStep);
    uint16_t list = (uint16_t)((*LIST_WORD & 0x85ff) | 0x500);
    Duel_TurnStep = step;
    *LIST_WORD = list;
}

/* Carries the end phase out step by step: lasting spells count their turns down, the phase's list of
 * effects runs, and the hand is trimmed to six cards */
GAME_FN(0x5a5120, CDECLCALL, uint32_t, EndPhase_Run, (void)) {
    uint32_t player = Duel_Phase & 1;
    uint32_t skip_turn = PLAYER_OF(player)->places[PLACE_ITSELF].state >> PLAYER_FLAG_SKIP_TURN & 1;

    switch (Duel_TurnStep >> 8) {
    case 0:
        if (!skip_turn) {
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_END_PHASE), 0, 0, 0);
            CALL(Trigger_Post, Duel_Phase & 1, TRIGGER_END_PHASE, 0);
        }
        DUEL.list_entry = 0;
        DUEL.list_step = 0;
        set_substep(2);
        return 0;

    case 2:
        if (CALL(EndPhase_FangOfCritias, player) == 0) return 0;
        next_substep_at_spells();
        /* fall through */
    case 3:
        /* the turn player's lasting spells count down first */
        while ((*LIST_WORD & 0x7f00) < 10 << 8) {
            uint32_t place = *LIST_WORD >> 8 & 0x7f;
            Place *spot = PLACE_OF(player, place);
            if (spot->card.id != 0 && spot->face_up &&
                (uint16_t)CALL(Card_Kind, spot->card.id) == 0x47 && !spot->negated) {
                uint32_t flags = DUEL.flags;
                if (!(flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY)) && !(flags & (1 << DUEL_FLAG_NO_EQUIPS))) {
                    CALL(Event_Post, EVENT_OF(player, EVENT_COUNT_TURNS), place, 1, 0);
                    DUEL.list_step++;
                    return 0;
                }
            }
            DUEL.list_step++;
        }
        next_substep_at_spells();
        /* fall through */
    case 4:
        /* then the other player's */
        while ((*LIST_WORD & 0x7f00) < 10 << 8) {
            uint32_t place = *LIST_WORD >> 8 & 0x7f;
            uint32_t other = 1 - player;
            Place *spot = &PLAYERS[other].places[place];
            if (spot->card.id != 0 && spot->face_up) {
                uint32_t kind = (uint16_t)CALL(Card_Kind, spot->card.id);
                if (kind == 0x15b) {
                    CALL(Event_Post, EVENT_OF(other, EVENT_COUNT_TURNS), place, 1, 0);
                    if (!skip_turn && spot->turns == 2) CALL(Place_Destroy, other, place, 0, 0);
                    DUEL.list_step++;
                    return 0;
                }
                if (kind == 0x4ce) {
                    CALL(Event_Post, EVENT_OF(other, EVENT_COUNT_TURNS), place, 1, 0);
                    if (!skip_turn && spot->turns == 1) CALL(Place_Destroy, other, place, 0, 0);
                    DUEL.list_step++;
                    return 0;
                }
            }
            DUEL.list_step++;
        }
        next_substep();
        return 0;

    case 5:
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t owner = i ^ player;
            for (uint32_t k = 0; k < 5; k++) {
                uint32_t place = PLACE_SPELL + k;
                Place *spot = &PLAYER_OF(owner)->places[PLACE_SPELL + k];
                uint32_t ekibyo = (uint16_t)CALL(Card_FromKind, KIND_EKIBYO_DRAKMORD);
                if (spot->card.id != ekibyo || !spot->face_up) continue;
                uint32_t attached = CALL(Place_AttachedTo, owner, place);
                uint32_t target = attached & 0xff;
                if (target != player) continue;
                CALL(Event_Post, EVENT_OF(owner, EVENT_COUNT_TURNS), place, 1, 0);
                if (skip_turn || spot->negated || spot->turns != 1) continue;
                CALL(Event_ShowEffect, owner, spot->card.id, place);
                spot->card.word &= 0xfffff000;
                uint32_t card = (uint16_t)CALL(Card_FromKind, KIND_EKIBYO_DRAKMORD);
                uint32_t destroyed = CALL(Place_Destroy, target, attached >> 8 & 0xff, owner != target, card);
                uint32_t again = CALL(Card_FromKind, KIND_EKIBYO_DRAKMORD);
                spot->card.word = (spot->card.word & 0xfffff000) | (again & 0xfff);
                if (destroyed != 0) CALL(Place_ReturnToHand, owner, place, 0, 0);
            }
        }
        next_substep();
        return 0;

    case 6:
        for (uint32_t i = 0; i < 2; i++) {
            uint32_t owner = i ^ player;
            for (uint32_t place = 0; place < 5; place++) {
                Place *spot = &PLAYER_OF(owner)->places[place];
                if (spot->card.id == 0) continue;
                uint32_t ignores_spells = CALL(Monster_IgnoresSpells, owner, place);
                uint32_t destroy = 0;
                uint32_t how = 0;
                if (owner == player) {
                    uint32_t turns = spot->turns_left;
                    if (turns != 0) {
                        CALL(Event_Post, EVENT_OF(owner, EVENT_SET_TURNS_LEFT), place, turns - 1, 0);
                        if (!skip_turn && turns - 1 == 0) {
                            destroy = 1;
                            how = 1;
                        }
                    }
                }
                if (CALL(Place_HasMark, owner, place, KIND_THE_EYE_OF_TIMAEUS) != 0) destroy = 1;
                if (ignores_spells == 0 && CALL(Place_HasMarkTag, owner, place, 0x8000) != 0) destroy = 1;
                if (CALL(Place_HasMark, owner, place, KIND_SUMMONER_OF_ILLUSIONS) != 0 || destroy != 0)
                    CALL(Place_Destroy, owner, place, how, 0);
            }
        }
        next_substep();
        return 0;

    case 7:
        if (skip_turn) return 1;
        set_substep(10);
        /* fall through */
    case 10: {
        uint16_t step = substep_after(Duel_TurnStep);
        *LIST_WORD &= 0x8000;
        Duel_TurnStep = step;
    }
        /* fall through */
    case 11:
        for (;;) {
            uint32_t entry = *LIST_WORD & 0xff;
            if (entry >= 10) {
                set_substep(100);
                return 0;
            }
            uint32_t handler = GAME_VAR(uint32_t, ADDR(EndPhase_List) + entry * 4);
            if (CALL_CDECL(handler, player) == 0) return 0;
                        *LIST_WORD &= 0x80ff;
            uint32_t done = *LIST_WORD & 0xff;
            *LIST_WORD ^= (uint16_t)(((done + 1) & 0xff) ^ done);
        }

    case 100: {
        if (CALL(Field_CountActiveBoth, KIND_INFINITE_CARDS) != 0) {
            next_substep();
            return 0;
        }
        uint32_t hand_count = PLAYER_OF(player)->hand_count;
        if (hand_count <= 6) {
            next_substep();
            return 0;
        }
        CALL(Question_Discard, player, hand_count - 6, 0, 0);
        return 0;
    }

    default:
        return 1;
    }
}
