#include "../types/cursor.h"

/* Skull Archfiend of Lightning: asks whether to pay 500 life points for its effect */
GAME_FN(0x57cb80, CDECLCALL, uint32_t, Cost_SkullArchfiend, (Effect *effect))
{
    uint32_t state = Ask_CostStep;
    uint32_t player = effect->player;

    switch (state >> 8) {
    case 1:
        if (Dialog_Answer == 0)
            return 0xffffffff;
        CALL(Player_PayLife, player, 500);
        return 1;
    case 0:
        break;
    default:
        return 1;
    }

    if (SEATS.computer >> player & 1) {
        Dialog_Answer = 1;
    } else {
        uint32_t card = CALL(Card_FromKind, KIND_SKULL_ARCHFIEND_OF_LIGHTNING);
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, guest_frame(), 0xe4, name);
        CALL(Dialog_SetText, guest_frame());
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        state = Ask_CostStep;
    }
    Ask_CostStep = ((state & 0xff00) + 0x100) ^ (uint8_t)Ask_CostStep;
    return 0;
}
