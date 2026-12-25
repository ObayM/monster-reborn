/* Carrying out normal, flip and special summons */
#include "../cards.h"
#include "../types/chain.h"
#include "../types/cursor.h"
#include "../types/summon.h"

/* carries out an attack or a card's move once the question before it is answered: 0 when it's done */
#define ACTION Summon_State   /* 1 wanted, 2 the other player asks, then the question */
#define TARGET Summon_Target   /* player, place in bits 1 to 5, then flags */
#define THEIRS ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) ^ TARGET) & 1)

/* one step of the summon that's going on, 0 when it's done */
GAME_FN(0x5ab820, CDECLCALL, uint32_t, Summon_Run, (void))
{
    if (!(ACTION & 1)) return 0;
    if (ACTION & 2 && THEIRS) {
        if (!(Pending_Questions & 0x40)) return 1;
    } else {
        static const uint32_t steps[] = {
            AT_Summon_StepNormal, AT_Summon_StepNormalAsk, AT_Summon_StepFlip,
            AT_Summon_StepSpecial, AT_Summon_StepSpecialAsk, AT_Summon_StepItself,
        };
        uint32_t question = (ACTION >> 2 & 7) - 1;
        if (question < 6 && !CALL_THIS(steps[question], TARGET)) return 1;   /* they keep two bits of what was left in ecx */
    }

    uint32_t target = TARGET;
    uint32_t player = target & 1;
    uint32_t place = target >> 1 & 0x1f;
    ACTION &= ~1;
    Place *spot = PLACE_OF(player, place);
    uint32_t card = spot->card.word;
    uint32_t id = card & 0xfff;
    if (id) {
        uint32_t face_up = spot->face_up;
        uint32_t how = 7;
        guest_shift(-8);
        uint16_t what = SERIAL(card)
            | (player | (target >> 1 & 0xf) << 1 | (target >> 15 & 1) << 5 | (target >> 14 & 1) << 6) << 8
            | (ORIG_STACK(uint16_t, 8) & 0x8000);
        switch (ACTION >> 2 & 7) {
        case 1: case 2: how = target & 0x4000 ? 5 : 8; break;
        case 3: how = CALL(Card_IsToon, id) ? 7 : 6; break;
        }

        if (Summon_How & 0x20) {
            uint32_t owner = PLACE_OF(TARGET, TARGET >> 1 & 0x1f)->card.owner;
            for (int i = 5; i < 10; i++) {
                Place *spell = PLACE_OF(owner, i);
                if (KIND(spell->card.id) != KIND_CARD_OF_SAFE_RETURN) continue;
                if (GAME_VAR(uint8_t, ADDR(Trigger_State))) CALL(Event_Post, EVENT_OF(owner, EVENT_SET_VALUE), i, 1, 0);
                else CALL(Effect_Queue,
                    (((how & 0x3f) | owner << 6) << 9 | (i & 0x1f) | 0x20) << 16 | spell->card.id,
                    SERIAL(spell->card.word), what);
            }
        }
        if (face_up) {
            player = TARGET & 1;
            place = TARGET >> 1 & 0x1f;
            if (!CALL(Monster_IgnoresSpells, player, place) && CALL(Field_CountActiveBoth, KIND_VENGEFUL_BOG_SPIRIT)) {
                uint32_t working = TARGET << 15 | EVENT_SHOW_WORKING;
                CALL(Event_Post, working, KIND_VENGEFUL_BOG_SPIRIT, 1, 0);
                CALL(Place_ChangeFlag, TARGET & 1, TARGET >> 1 & 0x1f, PLACE_FLAG_ATTACK_LOCKED, 1,
                    working, KIND_VENGEFUL_BOG_SPIRIT, 1, 0);
            }
            player = TARGET & 1;
            place = TARGET >> 1 & 0x1f;
            if (!CALL(Card_IsProhibited, id, SERIAL(PLACE_OF(player, place)->card.word))) switch (KIND(id)) {
            case KIND_TOON_DARK_MAGICIAN_GIRL: case KIND_TOON_GEMINI_ELF:
            case KIND_TOON_SUMMONED_SKULL: case KIND_BLUE_EYES_TOON_DRAGON:
                CALL(Place_ChangeFlag, TARGET & 1, TARGET >> 1 & 0x1f, PLACE_FLAG_ATTACK_LOCKED, 1);
                break;
            case KIND_JINZO:
                place = TARGET >> 1 & 0x1f;
                id = CALL(Card_FromKind, KIND_JINZO, place);
                CALL(Event_ShowEffect, TARGET & 1, id, place);
                CALL(Field_NegateTraps);
            }
        }
        CALL(Trigger_Post, TURN_OF, how, what);
        guest_shift(8);
    }
    if (ACTION & 2 && !THEIRS) CALL(Net_SendWords, 0xf05b, 0, 0, 0);
    return ACTION & 1;
}

/* the card word lying in the place the summon puts its card into */
static uint32_t Summon_PlaceCard(uint32_t target) {
    return GAME_VAR(uint32_t, ADDR(Place_Card) + (((((target >> 1) & 0x1f) * 0x24) + ((target & 1) * 0x351)) * 4));
}

/* steps Summon_State on to the next step of the summon */
static void AdvanceSummonStep(void) {
    uint16_t state = Summon_State;
    uint16_t next = (uint16_t)(((uint32_t)state & 0xffe0) + 0x20);
    next ^= state;
    next &= 0xfe0;
    state ^= next;
    Summon_State = state;
}

/* carries a normal summon one step further: tributes, showing the card, the negate question, then its own effect */
GAME_FN(0x5abd00, THISCALL, uint32_t, Summon_StepNormal, (uint32_t ecx_in)) {
    uint16_t encoded = (uint16_t)ecx_in;
    uint32_t state = Summon_State;
    uint32_t step = (state >> 5) & 0x7f;
    uint32_t target, card, kind, from_spot, pose;

    if (step > 8) return 1;

    switch (step) {
    case 0:
        Summon_State = (uint16_t)((state & 0xf03f) | 0x20);
        /* fall through */
    case 1:
        target = Summon_Target;
        if (target & 0x4000) {
            kind = CALL(Card_Kind, Summon_Card);
            CALL(Event_Post, (Summon_Target << 15) | EVENT_SUMMON_VOICE, kind, 0,
                       ((target >> 0x1a) & 1) + ((target >> 0x19) & 1));
            target = Summon_Target;
        }
        if (target & 0x2000000) {
            CALL(Event_Post, ((target >> 0x1c) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x10) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x4000000) {
            CALL(Event_Post, ((target >> 0x1d) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x13) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x8000000) {
            CALL(Event_Post, ((target >> 0x1e) << 15) | EVENT_MARK_TRIBUTE, (target >> 0x16) & 7, 0, 0);
            target = Summon_Target;
        }
        if (target & 0x2000000) {
            CALL(Place_Tribute, (target >> 0x1c) & 1, (target >> 0x10) & 7);
            target = Summon_Target;
        }
        if (target & 0x4000000) {
            CALL(Place_Tribute, (target >> 0x1d) & 1, (target >> 0x13) & 7);
            target = Summon_Target;
        }
        if (target & 0x8000000) {
            CALL(Place_Tribute, (target >> 0x1e) & 1, (target >> 0x16) & 7);
            target = Summon_Target;
        }
        pose = (((target >> 15) & 1) << 8) | ((target >> 14) & 1);
        from_spot = ((((target >> 1) & 0x1f)) << 8) | ((target >> 6) & 0xff);
        kind = CALL(Card_Kind, Summon_Card);
        CALL(Event_Post, (Summon_Target << 15) | EVENT_HAND_TO_MONSTER, kind, from_spot, pose);
        AdvanceSummonStep();
        return 0;
    case 2:
        target = Summon_Target;
        if (!(target & 0x4000)) {
            Summon_State = (uint16_t)((state & 0xf15f) | 0x140);
            return 0;
        }
        kind = CALL(Card_Kind, Summon_Card);
        CALL(Event_Post, (Summon_Target << 15) | EVENT_SHOW_SUMMON, kind, (target >> 1) & 0x1f, 0);
        state = Summon_State;
        Summon_State = (uint16_t)((state & 0xf07f) | 0x60);
        return 0;
    case 3: case 4: case 5: case 6: case 7:
        return CALL(Summon_AskNegate, 0x20);
    }

    /* step 8: the card is on the table, mark it summoned and run what its own effect does */
    target = Summon_Target;
    card = Summon_PlaceCard(target);
    if ((card & 0xfff) == 0) return 1;
    CALL(Event_Post, (target << 15) | EVENT_MARK_SUMMONED, (target >> 1) & 0x1f,
               (card & 0xffff0000) | Summon_How, 0);
    target = Summon_Target;
    CALL(Field_RunJenis, target & 1, (target >> 1) & 0x1f);
    target = Summon_Target;
    if (!(target & 0x4000)) goto done;
    card = Summon_PlaceCard(target);
    if (CALL(Card_IsProhibited, Summon_Card,
                   ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2) != 0)
        goto done;

    /* pack where it was summoned from and the card's serial number into the value its effect gets */
    target = Summon_Target;
    {
        uint8_t spot = (uint8_t)(((((target >> 15) & 1) << 4) | ((target >> 1) & 0xf)) << 1) | (uint8_t)(target & 1);
        uint32_t value = ((uint32_t)spot << 8) | ((uint32_t)encoded & 0xc0ff);
        uint32_t serial;
        encoded = (uint16_t)value;
        card = Summon_PlaceCard(target);
        serial = (((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2) ^ (encoded & 0xff);
        serial &= 0xff;
        encoded = (uint16_t)(value ^ serial);
    }
    kind = CALL(Card_Kind, Summon_Card) & 0xffff;

    {
        int queue_effect = 0, destroy_card = 0, switch_to_defense = 0;
        if (kind > KIND_SONIC_BIRD) {
            if (kind == KIND_BERFOMET || kind == KIND_COPYCAT || kind == KIND_BLIZZARD_DRAGON) queue_effect = 1;
            else if (kind == KIND_RARE_METAL_DRAGON) destroy_card = 1;
        } else if (kind == KIND_SONIC_BIRD) {
            queue_effect = 1;
        } else if (kind < 0x31d) {
            if (kind == KIND_TOTAL_DEFENSE_SHOGUN) switch_to_defense = 1;
            else if (kind == KIND_DARK_MAGICIAN_KNIGHT || kind == KIND_THE_FANG_OF_CRITIAS) queue_effect = 1;
        } else if (kind == KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            queue_effect = 1;
        } else if (kind == KIND_BERSERK_DRAGON) {
            destroy_card = 1;
        }
        if (switch_to_defense) {
            target = Summon_Target;
            if (!(target & 0x8000))
                CALL(Monster_SwitchPositionBy, target & 1, (target >> 1) & 0x1f, 0, 0, 0);
        } else if (queue_effect) {
            target = Summon_Target;
            card = Summon_PlaceCard(target);
            CALL(Effect_Queue,
                       (((target & 0x3e) | (target << 16) | 0x1440) << 15) | Summon_Card,
                       ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2,
                       (uint32_t)encoded);
        } else if (destroy_card) {
            target = Summon_Target;
            CALL(Event_ShowEffect, target & 1, (uint32_t)Summon_Card, (target >> 1) & 0x1f);
            target = Summon_Target;
            CALL(Place_Destroy, target & 1, (target >> 1) & 0x1f, 0, (uint32_t)Summon_Card);
        }
    }
done:
    AdvanceSummonStep();
    return 0;
}

/* bits 7 to 14 of Summon_NegateStep: which of the two negating cards */
static void next_negate_card(void)
{
    uint32_t state = Summon_NegateStep;
    GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) ^= (uint16_t)((((state & 0xff80) + 0x80) ^ state) & 0x7f80);
}

/* SUMMON.step is bits 5 to 11 of Summon_State */
static void next_summon_step(void) {
    uint16_t s = Summon_State;
    uint16_t d = (uint16_t)(((s & 0xffe0) + 0x20) ^ s) & 0xfe0;
    Summon_State = (uint16_t)(s ^ d);
}

static void end_summon_questions(void) {
    uint16_t s = Summon_State;
    Summon_State = (uint16_t)((s & 0xf11f) | 0x100);
}

/* where the monster being summoned lies, by the value that will go with an answer to it */
static Place *summoned_place(uint32_t summoned)
{
    return PLACE_OF(summoned >> 8 & 1, summoned >> 9 & 0xf);
}

/* Solemn Judgment and Horn of Heaven */
GAME_FN(0x5ac310, CDECLCALL, uint32_t, Summon_AskNegate, (uint32_t player)) {
    uint32_t target = Summon_Target;
    uint32_t spot = (uint8_t)((((target >> 1) & 0xf) << 1) | (target & 1));
    uint16_t summoned = (uint16_t)(spot << 8);
    
    summoned = (uint16_t)(summoned ^ ((Card_Serial(summoned_place(summoned)->card.word) ^ (summoned & 0xff)) & 0xff));

    summoned = (uint16_t)((summoned & 0xbfff) | (*(uint8_t *)&summoned_place(summoned)->flags & 2) << 13);

    summoned = (uint16_t)((summoned & 0xdfff) | (*(uint8_t *)&summoned_place(summoned)->flags & 1) << 13);
    
    uint32_t step = (Summon_State >> 5) & 0x7f;
    if (step - 3 > 4) return 1;
    uint32_t phase = Duel_Phase;

    if (step == 3) {
        if (CHAIN_STATE.count > 1) {
            end_summon_questions();
            return 0;
        }
        if (summoned_place(summoned)->card.id == 0) return 1;
        CHAIN_STATE.trigger_count = 0;
        GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) = (uint16_t)((Summon_NegateStep & 0x8000) | (phase & 1));
        Question_Result = 0;
        next_summon_step();
    } else if (step == 5) {
        if (Question_Result == 0) {
            next_negate_card();
            uint16_t s = Summon_State;
            uint16_t f = (uint16_t)(((s & 0xffe0) - 1) ^ s) & 0xfe0;
            Summon_State = (uint16_t)(s ^ f);
            return 0;
        }
        next_summon_step();
        return 0;
    } else if (step == 6) {
        uint32_t state = Summon_NegateStep & 0xffff;
        uint32_t who = state & 0x7f;
        uint32_t kind = ((const uint16_t *)&Summon_Negators)[state >> 7 & 0xff];
        uint32_t place = CALL(Field_FindSetReady, who, kind);
        CALL(Event_Post, EVENT_OF(who, EVENT_USE_SET_CARD), place, 0, 0);
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place * sizeof(Place) + (who & 1) * sizeof(Player));
        uint32_t serial = Card_Serial(card);
        uint32_t what = (((who << 6 | (player & 0x3f)) << 9 | (place & 0x1f)) << 16) | (card & 0xfff);
        CALL(Effect_Queue, what, serial, summoned & 0xffff);
        next_summon_step();
        return 0;
    } else if (step == 7) {
        if (CALL(Chain_Run) == 0) {
            end_summon_questions();
        }
        return 0;
    }
    /* cases 3 (continuing) and 4 */
    {
        uint32_t negate = Summon_NegateStep;
        if ((negate & 0x7f80) < 0x100) {
            do {
                uint32_t cur = Summon_NegateStep;
                uint32_t who = cur & 0x7f;
                uint32_t kind = ((const uint16_t *)&Summon_Negators)[(cur & 0xffff) >> 7 & 0xff];
                if (CALL(Field_CountSetReady, who, kind) != 0) {
                    uint16_t use[10];      /* an Effect, filled word by word */
                    use[0] = (uint16_t)CALL(Card_FromKind, kind);
                    use[1] = 0; use[2] = 0; use[3] = 0; use[4] = 0;
                    use[5] = 0; use[6] = 0; use[7] = 0; use[8] = 0; use[9] = 0;
                    use[1] = (uint16_t)(use[1] ^ (who & 1));
                    uint32_t set_place = CALL(Field_FindSetReady, who, kind);
                    use[1] = (uint16_t)(((((player & 0x3f) << 5) | (set_place & 0x1f)) << 1) | (use[1] & 0xf001));
                    uint32_t idx = (use[1] >> 1) & 0x1f;
                    use[8] = (uint16_t)summoned;
                    uint32_t serial = Card_Serial(PLACE_OF(who, idx)->card.word) << 5;
                    use[2] = (uint16_t)(use[2] ^ ((serial ^ use[2]) & 0x1fe0));
                    if (CALL(Effect_CanUseSet, (uint32_t)(uintptr_t)use, 0) != 0) {
                        CALL(Question_YesNo, who, kind);
                        next_summon_step();
                        return 0;
                    }
                }
                next_negate_card();
                negate = Summon_NegateStep;
            } while ((negate & 0x7f80) < 0x100);
        }
        phase = Duel_Phase;
        uint32_t cur = Summon_NegateStep;
        uint32_t asked = cur & 0x7f;
        uint32_t flipped = ((1 - asked) ^ (cur & 0xff)) & 0x7f;
        uint32_t next = (flipped ^ cur) & 0x807f;
        GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) = (uint16_t)next;
        if ((((phase & 1) ^ (next & 0xff)) & 0x7f) != 0) return 0;
        end_summon_questions();
        return 0;
    }
}

/* counts the step in bits 5 to 11 of Summon_State up by one, wrapping at 0x7f */
static uint16_t AdvanceStep(uint16_t state)
{
    return state ^ ((state + 0x20 ^ state) & 0xfe0);
}

/* asks for the position first */
GAME_FN(0x5ac870, THISCALL, uint32_t, Summon_StepNormalAsk, (uint32_t self))
{
    uint32_t state = (Summon_State >> 5) & 0x7f;

    if (state == 0) {
        uint32_t target = Summon_Target;
        uint32_t who_plays = ((Duel_Seats >> 1) & 3) >> (target & 1);

        if (who_plays & 1) {
            Dialog_Answer = (uint16_t)CALL(Cpu_PickSummonPosition, target & 1, Summon_Card, (target >> 14) & 1, 0);
        } else {
            CALL(Dialog_SetText, 0xf7u);
            uint32_t kind = CALL(Card_Kind, Summon_Card) & 0xffff;
            uint32_t face_up = (~Summon_Target >> 14) & 1;      /* the other way round in the dialog */
            CALL(Dialog_SetKind, DIALOG_POSITION, kind | (face_up << 16));
        }

        Summon_State = AdvanceStep(Summon_State);
        return 0;
    }

    if (state == 1) {
        uint32_t defense = Dialog_Answer & 1;
        uint32_t target = Summon_Target & ~0x8000u;
        uint32_t chosen = target | (defense << 15);

        Summon_Target = chosen;
        if (!(chosen & 0x8000u)) Summon_Target = chosen | 0x4000u;      /* face up also says not face down */

        return CALL(Summon_StepNormal, target);
    }

    return CALL(Summon_StepNormal, self);
}

/* moves the summon on to its next step */
static uint32_t summon_next_step(void) {
    uint16_t state = Summon_State;
    uint32_t stepped = (uint32_t)(state & 0xffe0) + 0x20;
    Summon_State = (uint16_t)(state ^ (((uint16_t)stepped ^ state) & 0xfe0));
    return 0;
}

/* the descriptor of the summoned card's flip effect, as Effect_Queue wants it */
static uint32_t flip_effect_word(void) {
    uint32_t target = Summon_Target;
    return (((target & 0x3e) | (target << 16) | 0x1840) << 15) | (uint32_t)Summon_Card;
}

/* one step of a flip summon: turn the card up, then run what its flip and summon effects do */
GAME_FN(0x5ac990, THISCALL, uint32_t, Summon_StepFlip, (uint32_t spot)) {
    uint32_t slot = spot & 0xffff;
    switch ((Summon_State >> 5) & 0x7f) {
    case 0: {
        uint32_t kind = CALL(Card_Kind, Summon_Card);
        uint32_t target = Summon_Target;
        CALL(Event_Post, (target << 15) | EVENT_SUMMON_VOICE, kind, 0, SUMMON_FLIP);
        target = Summon_Target;
        uint32_t player = target & 1;
        uint32_t place = (target >> 1) & 0x1f;
        if (!PLACE_OF(player, place)->defense) {
            CALL(Event_Post, (target << 15) | EVENT_TURN_OVER, place, 1, 2);
            Summon_WasDefense &= 0xff00;
        } else {
            CALL(Event_Post, (target << 15) | EVENT_SWITCH_POSITION, place, 1, 1);
            Summon_WasDefense = (Summon_WasDefense & 0xff01) | 1;
        }
        return summon_next_step();
    }
    case 1: {
        uint32_t toon = CALL(Card_IsToon, Summon_Card);
        uint32_t place = (Summon_Target >> 1) & 0x1f;
        uint32_t kind = CALL(Card_Kind, Summon_Card);
        uint32_t target = Summon_Target;
        CALL(Event_Post, (target << 15) | EVENT_SHOW_SUMMON, kind, place, toon ? 2 : 1);
        return summon_next_step();
    }
    case 2: {
        if ((uint16_t)CALL(Card_Level, Summon_Card) < 3) {
            int32_t fans = (int32_t)CALL(Field_CountActiveBoth, KIND_GOBLIN_FAN);
            if (fans > 0) {
                uint32_t target = Summon_Target;
                CALL(Event_Post, (target << 15) | EVENT_SHOW_WORKING, KIND_GOBLIN_FAN, 1, 0);
                uint32_t card = Summon_Card;
                target = Summon_Target;
                int32_t opponents_fans = (int32_t)CALL(Field_CountActive, 1 - (target & 1), KIND_GOBLIN_FAN);
                target = Summon_Target;
                CALL(Place_Destroy, target & 1, (target >> 1) & 0x1f, opponents_fans > 0 ? 1 : 0, card);
                return 1;
            }
        }
        return summon_next_step();
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return CALL(Summon_AskNegate, 0x21);
    case 8: {
        uint32_t target = Summon_Target;
        uint32_t place = (target >> 1) & 0x1f;
        if (PLAYERS[target & 1].places[place].card.id == 0)
            return 1;

        CALL(Event_Post, (target << 15) | EVENT_MARK_SUMMONED, place, Summon_How, 0);

        target = Summon_Target;
        CALL(Place_ChangeFlag, target & 1, (target >> 1) & 0x1f, PLACE_FLAG_POSITION_LOCKED, 1);

        target = Summon_Target;
        CALL(Field_RunJenis, target & 1, (target >> 1) & 0x1f);

        /* the spot the effect comes from, with the summoned card's serial number in it */
        target = Summon_Target;
        uint32_t high = (((target >> 15) & 1) << 4) | ((target >> 1) & 0xf);
        high = ((high << 1) | (target & 1)) & 0xff;
        uint32_t from = ((slot & 0xc0ff) | (high << 8)) & 0xffff;
        uint32_t serial = Card_Serial(PLAYERS[target & 1].places[(target >> 1) & 0x1f].card.word);
        from = (from ^ ((serial ^ from) & 0xff)) & 0xffff;

        uint32_t kind = CALL(Card_Kind, Summon_Card) & 0xffff;

        int queue_it = 0;
        if (kind > KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            if (kind == KIND_SONIC_BIRD || kind == KIND_BERFOMET || kind == KIND_COPYCAT || kind == KIND_BLIZZARD_DRAGON)
                queue_it = 1;
        } else if (kind == KIND_SENJU_OF_THE_THOUSAND_HANDS) {
            queue_it = 1;
        } else if (kind > KIND_THE_FANG_OF_CRITIAS) {
            if (kind == KIND_TOTAL_DEFENSE_SHOGUN) {
                uint32_t defender = Summon_Target;
                if (!(defender & 0x8000))
                    CALL(Monster_SwitchPositionBy, defender & 1, (defender >> 1) & 0x1f, 0, 0, 0);
            }
        } else if (kind == KIND_THE_FANG_OF_CRITIAS) {
            queue_it = 1;
        } else if (kind == KIND_CRASS_CLOWN) {
            if ((uint8_t)Summon_WasDefense != 0)
                queue_it = 1;
        } else if (kind == KIND_DARK_MAGICIAN_KNIGHT) {
            queue_it = 1;
        }

        if (queue_it) {
            uint32_t desc = flip_effect_word();
            CALL(Effect_Queue, desc, from & 0xff, from);
        }

        if (CALL(Card_HasFlipEffect, Summon_Card, 0) != 0) {
            uint32_t desc = flip_effect_word();
            if (CALL(Effect_CanQueue, desc, from & 0xff, from) != 0) {
                uint32_t flip_kind = CALL(Card_Kind, Summon_Card);
                uint32_t flipped = Summon_Target;
                CALL(Event_Post, (flipped << 15) | EVENT_FLIP_VOICE, flip_kind, 0, 0);
                CALL(Effect_Queue, desc, from & 0xff, from);
            }
        }
        return summon_next_step();
    }
    default:
        return 1;
    }
}

/* carries a special summon that is already running one step further */
GAME_FN(0x5acf10, THISCALL, uint32_t, Summon_StepSpecial, (uint32_t self))
{
    switch ((Summon_State >> 5) & 0x7f) {        /* the step the summon is at */
    case 0:
        /* the step goes to 2 */
        Summon_State = (Summon_State & 0xf01f) | (2 << 5);
        /* fall through */
    case 2:
        if (SUMMON.face_up) {
            uint32_t target = SUMMON.target;
            uint32_t kind = CALL(Card_Kind, (target & 0xffff0000) | SUMMON.card);
            CALL(Event_Post, (SUMMON.target << 15) | EVENT_SUMMON_VOICE, kind, 0, HOW_SPECIAL);
        }
        break;
    case 3: {
        uint32_t kind = CALL(Card_Kind, SUMMON.card);
        if ((kind & 0xffff) >= KIND_INSECT_MONSTER_TOKEN) {
            kind = CALL(Card_Kind, SUMMON.card);
            if ((kind & 0xffff) <= KIND_SLIME_TOKEN) {
                uint32_t copy = SUMMON.copy.word;
                uint32_t spot = SUMMON.face_up | (SUMMON.defense << 1) | ((SUMMON.place & 0xf) << 4);
                CALL(Event_Post, (SUMMON.target << 15) | EVENT_PUT_SPECIAL_SUMMON, spot << 8,
                     (kind & 0xffff0000) | (copy & 0xffff), copy >> 16);
                break;
            }
        }
        uint32_t copy = SUMMON.copy.word;
        CALL(Event_Post, EVENT_SPECIAL_SUMMON, TABLE_SPOT(SUMMON.player, SUMMON.place), Card_Serial(copy),
             (SUMMON.defense << 8) | SUMMON.face_up);
        break;
    }
    case 4: {
        Place *place = PLACE_OF(SUMMON.player, SUMMON.place);
        if (place->card.id == 0)
            return 1;
        CALL(Event_Post, (SUMMON.target << 15) | EVENT_MARK_SUMMONED, SUMMON.place,
             (place->card.word & 0xffff0000) | SUMMON.how, 0);
        if (!SUMMON.face_up)
            break;
        uint32_t spot = (SUMMON.defense << 5) | ((SUMMON.place & 0xf) << 1) | SUMMON.player;
        uint32_t from = ((spot << 8) | (self & 0xc0ff)) & 0xffff;
        from = (from & 0xff00) | (Card_Serial(PLACE_OF(SUMMON.player, SUMMON.place)->card.word) & 0xff);
        uint32_t kind = CALL(Card_Kind, SUMMON.card) & 0xffff;
        if (kind == KIND_COPYCAT || kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) {
            uint32_t target = SUMMON.target;
            CALL(Effect_Queue, (((target & 0x3e) | (target << 16) | 0x1c40) << 15) | SUMMON.card,
                 from & 0xff, from);
        }
        break;
    }
    default:
        return 1;
    }
    /* on to the next step */
    Summon_State = (Summon_State & 0xf01f) | ((Summon_State + 0x20) & 0xfe0);
    return 0;
}

/* asks for the position of a special summon: the computer picks one itself, a player gets the position dialog */
GAME_FN(0x5ad210, THISCALL, uint32_t, Summon_StepSpecialAsk, (uint32_t self)) {
    if (SUMMON.step == 1) {
        SUMMON.defense = Dialog_Answer & 1;
        if (!SUMMON.defense) SUMMON.face_up = 1;
        SUMMON.step++;
        return CALL(Summon_StepSpecial, (self & 0xffff0000u) | Summon_State);
    }
    if (SUMMON.step != 0) return CALL(Summon_StepSpecial, (self & 0xffff0000u) | Summon_State);

    uint32_t target = Summon_Target;
    if (IS_COMPUTER(SUMMON.player)) {
        Dialog_Answer = (uint16_t)CALL(Cpu_PickSummonPosition, SUMMON.player, Summon_Card, (target >> 14) & 1, 0);
    } else {
        CALL(Dialog_SetText, 0xf7u);
        uint16_t kind = (uint16_t)CALL(Card_Kind, Summon_Card);
        uint32_t face_down = (~Summon_Target >> 14) & 1;    /* read again here, the dialogs ran in between */
        CALL(Dialog_SetKind, DIALOG_POSITION, kind | face_down << 16);
    }
    SUMMON.step++;
    return 0;
}

/* one step of a summon where a monster brings itself onto the table by its own effect */
GAME_FN(0x5ad350, THISCALL, uint32_t, Summon_StepItself, (uint32_t self)) {
    switch (SUMMON.step) {
    case 0:
        if (SUMMON.face_up) {
            uint32_t kind = CALL(Card_Kind, (Summon_Target & 0xffff0000) | (uint32_t)Summon_Card);
            CALL(Event_Post, (Summon_Target << 15) | EVENT_SUMMON_VOICE, kind, 0, 5);
        }
        if (SUMMON.tributes & 1) {
            uint32_t number = ((Summon_Target >> 28) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute1, 0, 0);
        }
        if (SUMMON.tributes & 2) {
            uint32_t number = ((Summon_Target >> 29) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute2, 0, 0);
        }
        if (SUMMON.tributes & 4) {
            uint32_t number = ((Summon_Target >> 30) << 15) | EVENT_MARK_TRIBUTE;
            CALL(Event_Post, number, SUMMON.tribute3, 0, 0);
        }
        if (SUMMON.tributes & 1)
            CALL(Place_Tribute, SUMMON.tribute_players & 1, SUMMON.tribute1);
        if (SUMMON.tributes & 2)
            CALL(Place_Tribute, (SUMMON.tribute_players >> 1) & 1, SUMMON.tribute2);
        if (SUMMON.tributes & 4)
            CALL(Place_Tribute, (SUMMON.tribute_players >> 2) & 1, SUMMON.tribute3);
        SUMMON.step++;
        return 0;
    case 1: {
        uint32_t position = SUMMON.defense << 8 | SUMMON.face_up;
        uint32_t serial = Card_Serial(Summon_CardCopy);
        uint32_t spot = SUMMON.place << 8 | SUMMON.player;
        CALL(Event_Post, EVENT_SPECIAL_SUMMON, spot, serial, position);
        if (CALL(Card_CanSummonItself, Summon_Card))
            SUMMON.step = 3;
        else
            SUMMON.step = 8;
        return 0;
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return CALL(Summon_AskNegate, 0x22);
    case 8: {
        uint32_t card = PLACE_OF(SUMMON.player, SUMMON.place)->card.word;
        if ((card & 0xfff) == 0)
            return 1;
        uint32_t how = (card & 0xffff0000) | (uint32_t)Summon_How;
        CALL(Event_Post, (Summon_Target << 15) | EVENT_MARK_SUMMONED, SUMMON.place, how, 0);
        uint32_t target = Summon_Target;
        if (target & 0x4000) {
            uint32_t where = ((((target >> 15) & 1) << 4) | ((target >> 1) & 0xf)) << 1 | (target & 1);
            uint32_t link = (where << 8) | (self & 0xc0ff);
            uint32_t serial = Card_Serial(PLACE_OF(target & 1, (target >> 1) & 0x1f)->card.word);
            link = (link ^ ((serial ^ (link & 0xff)) & 0xff)) & 0xffff;
            uint16_t kind = (uint16_t)CALL(Card_Kind, Summon_Card);
            if (kind == KIND_COPYCAT || kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) {
                uint32_t desc = ((Summon_Target & 0x3e) | (Summon_Target << 16) | 0x1c40) << 15;
                CALL(Effect_Queue, desc | (Summon_Card & 0xffff), link & 0xff, link & 0xffff);
            }
        }
        SUMMON.step++;
        return 0;
    }
    default:
        return 1;
    }
}

/* the other computer started it */
GAME_FN(0x5ad710, CDECLCALL, void, Summon_StartReceived, (void)) {
    uint16_t state = SUMMON.state;
    SUMMON.negate_step &= 0x8000;
    SUMMON.was_defense &= 0xff00;
    SUMMON.state = (state & 0xf01f) | 3;
}

GAME_FN(0x5ad740, CDECLCALL, void, Summon_FromHand, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, int32_t p5)) {
    uint32_t v, e, idx;
    if ((int32_t)p3 < 0) return;
    v = ((((p2 & 0xff) << 5) | (p3 & 0x1f)) << 1) |
        ((Summon_Target & 0xffffc000u) ^ (p1 & 1));
    if (p5 != 0) {
        v = (v & 0xffff7fffu) | 0x4000;
    } else {
        v = (v & 0xffffbfffu) | 0x8000;
    }
    Summon_Target = v;
    e = CALL(Field_CountActiveBoth, 0x47f);
    v = Summon_Target;
    if (e != 0) v |= 0x4000;
    if (p4 != 0) {
        uint32_t b0 = p4 & 0xff;
        uint32_t b1 = (p4 >> 8) & 0xff;
        uint32_t b2 = (p4 >> 16) & 0xff;
        uint32_t t;
        t = (b2 & 0x10) << 1;
        t |= (b1 & 0x10);
        t <<= 1;
        t |= (b0 & 0x10);
        t <<= 2;
        t |= (b2 & 7);
        t <<= 2;
        t |= (b2 & 0x80);
        t <<= 1;
        t |= (b1 & 0x87);
        t <<= 1;
        t |= (b0 & 0x80);
        t <<= 2;
        t |= (b0 & 7);
        t <<= 16;
        Summon_Target = t | (v & 0x8000ffffu);
    } else {
        Summon_Target = v & 0xf1ffffffu;
    }
    idx = p2 + (p1 & 1) * 0x351 ;
    {
        uint32_t old84 = GAME_VAR(uint32_t, ADDR(Summon_Card)) & 0xffff0000u;
        Summon_How = 2;
        uint32_t w = Summon_State;
        w = (w & 0xffe7) | 4;
        uint32_t tv = GAME_VAR(uint32_t, ADDR(Player_Hand) + idx * 4);
        Summon_State = (uint16_t)w;
        GAME_VAR(uint32_t, ADDR(Summon_Card)) = (tv & 0xfff) | old84;
    }
    CALL(Player_PayChainEnergy, p1);
    CALL(Summon_Start);
}

/* Marks the summon as running; over the network the other screen has to run it too */
GAME_FN(0x5ad8c0, CDECLCALL, void, Summon_Start, (void)) {
    uint16_t state = Summon_State;
    uint32_t target = Summon_Target;
    GAME_VAR(uint16_t, ADDR(Summon_NegateStep)) &= 0x8000;
    Summon_WasDefense &= 0xff00;
    /* going on again, keeping the kind and how far it is */
    state = (uint16_t)((state & 0xf01d) | 1);
    Summon_State = state;
    if ((target & 0x4000) || (GAME_VAR(uint8_t, ADDR(Summon_How)) & HOW_SPECIAL)) {
        CALL(Player_ChangeFlag, target & 1, PLAYER_FLAG_SUMMONED, 1);
        target = Summon_Target;
        state = Summon_State;
    }
    if (Duel_Phase & 0x10) {
        uint32_t other_player = (uint8_t)~Duel_Seats;
        if (((other_player & 1) ^ (target & 1)) == 0) {
            state = (uint16_t)(state | 2);
            Summon_State = state;
            CALL(Net_Send, 0xf05a, ADDR(Summon_Target), 0x14);
            Pending_Questions = Pending_Questions & 0xffffffbf;
        }
    }
}

/* Starts the flip summon of the monster in the given place */
GAME_FN(0x5ad960, CDECLCALL, uint32_t, Summon_Flip, (uint32_t player, uint32_t place)) {
    uint32_t owner = player & 1;
    uint32_t old_target = Summon_Target;
    /* player, place, it came from the same place, face up and not in defense; tributes and their players stay */
    uint32_t target = (place & 0xff) | 0x100;
    target = (target << 5) | (place & 0x1f);
    target = (target << 1) | ((old_target & 0xf1ff4000u) ^ owner);
    Summon_How = HOW_NORMAL;
    Summon_Target = target;

    uint32_t card_addr = ADDR(Place_Card) + place * 0x90u + owner * 0xd44u;
    uint32_t card = *(uint32_t *)card_addr;
    uint32_t old_card = GAME_VAR(uint32_t, ADDR(Summon_Card));
    uint16_t word = *(uint16_t *)card_addr;
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (card & 0xfff) | (old_card & 0xffff0000u);

    uint16_t old_state = Summon_State;
    Summon_State = (uint16_t)((old_state & 0xffef) | 0xc);      /* kind = SUMMON_FLIP */
    if (CALL(Card_IsToon, (uint32_t)(word & 0xfff)) != 0)
        Summon_How = HOW_SPECIAL;
    return CALL(Summon_Start);
}

/* Starts a special summon of the given card into a free zone; from_place says which pile it came from,
 * index where in that pile it lies */
GAME_FN(0x5ada20, CDECLCALL, uint32_t, Summon_Special,
        (uint32_t player, Card *card, uint32_t face_up, uint32_t defense, uint32_t how, int32_t from_place, uint32_t index)) {
    uint32_t zone = CALL(Field_FindFreeZone, player);
    if ((int32_t)zone < 0) {
        return zone;
    }

    if (from_place == -1) {
        zone = index;
        from_place = 0;
    }

    /* Light of Intervention: monsters always come out face up */
    uint32_t shown;
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) == 0) {
        shown = face_up;
    } else {
        shown = 1;
    }
    shown &= 1;

    uint32_t target = SUMMON.target;
    target &= 0xffffffc0u;
    target ^= (player & 1u);
    target |= (zone & 0x1fu) << 1;
    target &= 0xf1ff003fu;

    uint32_t from = (index << 4) + (uint32_t)from_place;
    from = (from << 6) & 0x3fc0u;
    from ^= target;

    uint32_t old_card = GAME_VAR(uint32_t, ADDR(Summon_Card));
    uint32_t position = (defense & 1u) << 1;
    position |= shown;
    position <<= 14;
    from |= position;

    SUMMON.target = from;

    uint32_t id = card->word;
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (old_card & 0xffff0000u) | (id & 0xfffu);

    CALL(Card_Copy, &SUMMON.copy, card);

    uint16_t state = SUMMON.state;
    SUMMON.state = (state & 0xfff3u) | 0x10u;

    uint16_t how_bits = (uint16_t)(how | HOW_SPECIAL);
    SUMMON.how = how_bits;
    if (from_place == PLACE_GRAVE) {
        SUMMON.how = how_bits | HOW_FROM_GRAVE;
    }

    return CALL(Summon_Start);
}

/* Asks where to put a special summon and starts it, keeping what was already picked for it */
GAME_FN(0x5adb10, CDECLCALL, void, Summon_SpecialAsk,
        (uint32_t side, uint32_t *card, uint32_t face_up, uint32_t how, int32_t from_place, uint32_t from_index)) {
    int32_t zone = (int32_t)CALL(Field_FindFreeZone, side);
    if (zone >= 0) {
        uint32_t place = (uint32_t)zone;
        if (from_place == -1) {
            from_place = 0;
            place = from_index;
        }

        /* Light of Intervention: nothing may be set face down */
        uint32_t shown = (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) == 0) ? face_up : 1;

        uint32_t target = SUMMON.target & 0xffffffc0;
        target ^= side & 1;
        target |= (place & 0x1f) << 1;
        target &= 0xf1ff003f;

        uint32_t card_word = GAME_VAR(uint32_t, ADDR(Summon_Card)) & 0xffff0000;
        uint32_t from_bits = (((from_index << 4) + (uint32_t)from_place) << 6) & 0x3fc0;
        from_bits ^= target;
        from_bits |= (shown & 1) << 14;
        SUMMON.target = from_bits;

        GAME_VAR(uint32_t, ADDR(Summon_Card)) = (*card & 0xfff) | card_word;
        CALL(Card_Copy, &SUMMON.copy, card);

        SUMMON.state = (SUMMON.state & 0xfff7) | 0x14;

        SUMMON.how = (uint16_t)(how | HOW_SPECIAL);
        if (from_place == PLACE_GRAVE)
            SUMMON.how |= HOW_FROM_GRAVE;

        CALL(Summon_Start);
    }
}

/* Special summon of a monster that brings itself out of the hand by its own effect */
GAME_FN(0x5adbf0, CDECLCALL, void, Summon_Itself,
        (uint32_t player, uint32_t hand_index, uint32_t place, uint32_t tributes, uint32_t defense)) {
    if ((int32_t)place < 0)
        return;

    uint32_t target = (SUMMON.target & 0xffff4000) ^ (player & 1);
    target |= (place & 0x1f) << 1 | (hand_index & 0xff) << 6 | 0x4000 | (defense == 0) << 15;

    /* the tributes, one byte each: its place, bit 4 whose monster it is, bit 7 that it is given */
    if (tributes == 0) {
        SUMMON.target = target & 0xf1ffffff;
    } else {
        uint32_t second = (tributes >> 8) & 0xff;
        uint32_t third = (tributes >> 16) & 0xff;
        uint32_t packed = (third & 0x10) << 2 | (second & 0x10) << 1 | (tributes & 0x10);
        packed = packed << 2 | (third & 7);
        packed = packed << 2 | (third & 0x80);
        packed = packed << 1 | (second & 0x87);
        packed = packed << 1 | (tributes & 0x80);
        packed = packed << 2 | (tributes & 7);
        SUMMON.target = packed << 16 | (target & 0x8000ffff);
    }

    Card *card = &PLAYER_OF(player)->hand[hand_index];
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (GAME_VAR(uint32_t, ADDR(Summon_Card)) & 0xffff0000) | (card->word & 0xfff);
    CALL(Card_Copy, &SUMMON.copy, card);

    uint16_t state = SUMMON.state;
    SUMMON.how = HOW_PROPERLY | HOW_SPECIAL;
    SUMMON.state = (state & 0xfffb) | SUMMON_ITSELF << 2;

    CALL(Player_PayChainEnergy, player);
    CALL(Summon_Start);
}
