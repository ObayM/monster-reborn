#include "../types/chain.h"
#include "../types/events.h"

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
