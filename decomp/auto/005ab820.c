#include "../cards.h"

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
