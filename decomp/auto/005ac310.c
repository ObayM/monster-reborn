#include "../types/chain.h"
#include "../types/events.h"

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
