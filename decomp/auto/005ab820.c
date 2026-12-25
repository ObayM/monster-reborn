#include "../cards.h"

/* carries out an attack or a card's move once the question before it is answered: 0 when it's done */
#define ACTION GAME_VAR(uint16_t, Summon_State)   /* 1 wanted, 2 the other player asks, then the question */
#define TARGET GAME_VAR(uint32_t, Summon_Target)   /* player, place in bits 1 to 5, then flags */
#define THEIRS ((GAME_VAR(uint32_t, Duel_Seats) ^ TARGET) & 1)
/* one step of the summon that's going on, 0 when it's done */
GAME_FN(0x5ab820, CDECLCALL, uint32_t, Summon_Run, (void))
{
    if (!(ACTION & 1)) return 0;
    if (ACTION & 2 && THEIRS) {
        if (!(GAME_VAR(uint8_t, Pending_Questions) & 0x40)) return 1;
    } else {
        static const uint32_t questions[] = { AT_Summon_StepNormal, AT_Summon_StepNormalAsk, AT_Summon_StepFlip, AT_Summon_StepSpecial, AT_Summon_StepSpecialAsk, AT_Summon_StepItself };
        uint32_t question = (ACTION >> 2 & 7) - 1;
        if (question < 6 && !CALL_THIS(questions[question], TARGET)) return 1;   /* they keep two bits of what was left in ecx */
    }
    uint32_t target = TARGET, player = target & 1, place = target >> 1 & 0x1f;
    ACTION &= ~1;
    uint32_t card = CARD(PLACE(player, place)), id = card & 0xfff;
    if (id) {
        uint32_t open = PLACE(player, place)[6] & 2, how = 7;
        guest_shift(-8);
        uint16_t what = SERIAL(card) | (player | (target >> 1 & 0xf) << 1 | (target >> 15 & 1) << 5 | (target >> 14 & 1) << 6) << 8 | (ORIG_STACK(uint16_t, 8) & 0x8000);
        switch (ACTION >> 2 & 7) {
        case 1: case 2: how = target & 0x4000 ? 5 : 8; break;
        case 3: how = CALL(Card_IsToon, id) ? 7 : 6; break;
        }
        if (GAME_VAR(uint8_t, Summon_How) & 0x20) {
            uint32_t owner = CARD(PLACE(TARGET, TARGET >> 1 & 0x1f)) >> 12 & 1;
            for (int i = 5; i < 10; i++) {
                uint8_t *p = PLACE(owner, i);
                if (KIND(ID(p)) != 0x595) continue;
                if (GAME_VAR(uint8_t, Trigger_State)) CALL(Event_Post, (owner ? 0x8000 : 0) | 0x88, i, 1, 0);
                else CALL(Effect_Queue, (((how & 0x3f) | owner << 6) << 9 | (i & 0x1f) | 0x20) << 16 | ID(p), SERIAL(CARD(p)), what);
            }
        }
        if (open) {
            uint32_t extra[4];
            player = TARGET & 1, place = TARGET >> 1 & 0x1f;
            if (!CALL(Monster_IgnoresSpells, player, place) && CALL(Field_CountActiveBoth, 0x610)) {
                extra[0] = TARGET << 15 | 0x1e;
                CALL(Event_Post, extra[0], 0x610, 1, 0);
                CALL(Place_ChangeFlag, TARGET & 1, TARGET >> 1 & 0x1f, 0x12, 1, extra[0], 0x610, 1, 0);
            }
            player = TARGET & 1, place = TARGET >> 1 & 0x1f;
            if (!CALL(Card_IsProhibited, id, SERIAL(CARD(PLACE(player, place))))) switch (KIND(id)) {
                case 0x2d6: case 0x2d7: case 0x2d8: case 0x2fe:
                    CALL(Place_ChangeFlag, TARGET & 1, TARGET >> 1 & 0x1f, 0x12, 1);
                    break;
                case 0x2ef:
                    place = TARGET >> 1 & 0x1f;
                    id = CALL(Card_FromKind, 0x2ef, place);
                    CALL(Event_ShowEffect, TARGET & 1, id, place);
                    CALL(CheckFlags_PostEvent);
            }
        }
        CALL(Trigger_Post, TURN_OF, how, what);
        guest_shift(8);
    }
    if (ACTION & 2 && !THEIRS) CALL(Net_SendWords, 0xf05b, 0, 0, 0);
    return ACTION & 1;
}
