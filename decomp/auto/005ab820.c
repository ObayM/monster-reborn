#include "../cards.h"

/* carries out an attack or a card's move once the question before it is answered: 0 when it's done */
#define ACTION GAME_VAR(uint16_t, 0xa5508e)   /* 1 wanted, 2 the other player asks, then the question */
#define TARGET GAME_VAR(uint32_t, 0xa55080)   /* player, place in bits 1 to 5, then flags */
#define THEIRS ((GAME_VAR(uint32_t, Duel_Seats) ^ TARGET) & 1)
GAME_FN(0x5ab820, CDECLCALL, uint32_t, RunAction_5ab820, (void))
{
    if (!(ACTION & 1)) return 0;
    if (ACTION & 2 && THEIRS) {
        if (!(GAME_VAR(uint8_t, 0xa58260) & 0x40)) return 1;
    } else {
        static const uint32_t questions[] = { 0x5abd00, 0x5ac870, 0x5ac990, AT_StateMachine_Step_5acf10, AT_StateStep_5ad210, AT_Duel_StepState };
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
        if (GAME_VAR(uint8_t, 0xa5508c) & 0x20) {
            uint32_t owner = CARD(PLACE(TARGET, TARGET >> 1 & 0x1f)) >> 12 & 1;
            for (int i = 5; i < 10; i++) {
                uint8_t *p = PLACE(owner, i);
                if (KIND(ID(p)) != 0x595) continue;
                if (GAME_VAR(uint8_t, 0xa55c94)) CALL(Event_Post_5b9170, (owner ? 0x8000 : 0) | 0x88, i, 1, 0);
                else CALL(sub_5ba490, (((how & 0x3f) | owner << 6) << 9 | (i & 0x1f) | 0x20) << 16 | ID(p), SERIAL(CARD(p)), what);
            }
        }
        if (open) {
            uint32_t extra[4];
            player = TARGET & 1, place = TARGET >> 1 & 0x1f;
            if (!CALL(Monster_IgnoresSpells, player, place) && CALL(Field_CountActiveBoth, 0x610)) {
                extra[0] = TARGET << 15 | 0x1e;
                CALL(Event_Post_5b9170, extra[0], 0x610, 1, 0);
                CALL(Flags_CheckAndUpdate, TARGET & 1, TARGET >> 1 & 0x1f, 0x12, 1, extra[0], 0x610, 1, 0);
            }
            player = TARGET & 1, place = TARGET >> 1 & 0x1f;
            if (!CALL(Card_IsProhibited, id, SERIAL(CARD(PLACE(player, place))))) switch (KIND(id)) {
                case 0x2d6: case 0x2d7: case 0x2d8: case 0x2fe:
                    CALL(Flags_CheckAndUpdate, TARGET & 1, TARGET >> 1 & 0x1f, 0x12, 1);
                    break;
                case 0x2ef:
                    place = TARGET >> 1 & 0x1f;
                    id = CALL(Card_FromKind, 0x2ef, place);
                    CALL(sub_578390, TARGET & 1, id, place);
                    CALL(CheckFlags_PostEvent);
            }
        }
        CALL(sub_598590, TURN_OF, how, what);
        guest_shift(8);
    }
    if (ACTION & 2 && !THEIRS) CALL(sub_5bd050, 0xf05b, 0, 0, 0);
    return ACTION & 1;
}
