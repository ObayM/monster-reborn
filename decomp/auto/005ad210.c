#include "../types/cursor.h"
#include "../types/summon.h"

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
