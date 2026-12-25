#include "../types/cursor.h"

/* Revival Jam's cost: pay 1000 life points to bring it back from the graveyard */
GAME_FN(0x57dc40, CDECLCALL, uint32_t, Cost_RevivalJam, (Effect *effect))
{
    if (effect->index != 0x15)
        return 1;

    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        uint32_t player = effect->player;
        if (PLAYER_OF(player)->life <= 1000)
            return 0xffffffff;
        if (IS_COMPUTER(player)) {
            Dialog_Answer = 1;
        } else {
            char text[256];
            uint32_t name = CALL(Card_Name, effect->id);
            CALL(Format_ExpandString, text, 0x48, name);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        }
    } else if (step == 1) {
        if (Dialog_Answer != 0) {
            CALL(Player_PayLife, effect->player, 1000);
            uint16_t from = FIELD(uint16_t, effect, 2);
            uint32_t turns = ((~from ^ Duel_Phase) & 1) + 1;
            uint32_t value = (FIELD(uint16_t, effect, 4) >> 5 & 0xff) << 8 | (turns << 4 | LINK_MARK);
            CALL(Player_AddMark, from & 1, effect->id, value);
        }
    } else {
        return 0xffffffff;
    }

    Ask_CostStep = Ask_CostStep + 0x100;
    return 0;
}
