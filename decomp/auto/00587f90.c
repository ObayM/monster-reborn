#include "../cards.h"

/* Flute of Summoning Dragon: pick up to two dragons in the hand and special summon them */
GAME_FN(0x587f90, CDECLCALL, uint16_t, Run_FluteOfSummoningDragon, (Effect *effect)) {
    uint8_t buf[256];
    uint32_t state = Ask_RunStep;

    if (effect->negated) return 0;

    switch (state) {
    case 100:  /* done: let the trigger go */
        CALL(Trigger_Release);
        return 0;

    case 0x7d: {  /* a dragon was summoned: count it, and stop after two */
        uint32_t asked = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        uint32_t next = ((asked & 0xff00) + 0x100) ^ (asked & 0xff);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)next;
        return ((next & 0xff00) < 0x200 ? 0x1b : 0) + 100;
    }

    case 0x7e:  /* wait for a card in the hand to be picked */
        if (Dialog_Answer != 0) {
            uint32_t spot;
            uint16_t card;

            if (CANCELLED) return 0x7f;
            if (!CALL(Pick_ClickedOn, 1)) return 0x7e;

            spot = ADDR(Player_Hand) + 4 * (Cursor_Index + (uint32_t)(FIELD(uint8_t, effect, 2) & 1) * 0x351);
            card = *(uint16_t *)(uintptr_t)spot;

            if ((int16_t)CALL(Card_Type, (uint32_t)(card & 0xfff)) != 1) return 0x7e;  /* dragons only */
            if (CALL(Card_IsSpecialSummonOnly, (uint32_t)(card & 0xfff))) return 0x7e;
            if (!CALL(Pick_IsConfirmed)) return 0x7e;

            {
                uint32_t player = FIELD(uint8_t, effect, 2) & 1;
                spot = ADDR(Player_Hand) + 4 * (Cursor_Index + player * 0x351);
                CALL(Summon_SpecialAsk, player, (uint32_t *)(uintptr_t)spot, 1, 0, 0xb, Cursor_Index);
            }
            return 0x7d;
        }
        break;

    case 0x80: {  /* the hand was shown: forget the count and drop back to the asking step */
        uint8_t step, delta;

        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) &= 0x00ff;
        step = Ask_RunStep;
        delta = (uint8_t)((step - 1) ^ step);
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) ^= (uint16_t)delta;

        CALL(Trigger_Hold);
    }
    /* fall through */

    case 0x7f: {  /* ask which card to summon, then wait for the answer */
        int32_t usable = (int32_t)CALL(CanUse_FluteOfSummoningDragon, effect, 0, 0);
        if (usable != 0) {
            if (Ask_RunCount != 0) {
                CALL(Dialog_SetText, 0x23);
                CALL(Dialog_SetKind, 1, 0);
                return 0x7e;
            }
            CALL(Format_ExpandString, buf, 0x24, 0x1f5);
            CALL(Dialog_SetText, buf);
            Dialog_Answer = 1;
            return 0x7e;
        }
        break;
    }

    default:
        return 0;
    }

    return 100;
}
