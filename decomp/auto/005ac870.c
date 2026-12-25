#include "../types/cursor.h"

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
