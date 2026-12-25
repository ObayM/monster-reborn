#include "../types/cursor.h"

/* Asks the player on the screen whether to pay the cost; the answer arrives on the next call */
GAME_FN(0x57cd40, THISCALL, uint32_t, Cost_AskIfWanted, (uint32_t self)) {
    Effect *effect = (Effect *)(uintptr_t)ORIG_STACK(uint32_t, 0x104);

    if (effect->part != 1)
        return 1;

    uint32_t seats = ((uint32_t)Duel_Seats >> 1) & 3;
    if (((seats >> (effect->player & 1)) & 1) != 0)
        return 1;

    uint32_t step = ((uint32_t)Ask_CostStep >> 8) & 0xff;
    if (step == 0) {
        uint8_t *buf = (uint8_t *)guest_frame();
        uint32_t name = CALL(Card_Name, (self & 0xffff0000u) | effect->id);

        CALL(Format_ExpandString, buf, KIND_ENCHANTING_MERMAID, name);
        CALL(Dialog_SetText, buf);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);

        uint32_t word = Ask_CostStep;
        Ask_CostStep = (uint16_t)((((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu);
        return 0;
    }
    if (step == 1)
        return Dialog_Answer != 0 ? 1 : 0xffffffff;

    return 1;
}
