#include "../types/cursor.h"

/* Lets the player send a card from their hand to the bottom of the deck */
GAME_FN(0x585b10, CDECLCALL, uint16_t, Run_YadoKaru, (Effect *effect)) {
    if (effect->negated)
        return 0;
    if (IS_COMPUTER(effect->player))
        return 0;

    switch (Ask_RunStep) {
    case 0x7e:
        if (Dialog_Answer == 0)
            return 0;
        if (Input_Pressed & INPUT_CANCEL)
            return 0x80;
        if (CALL(Pick_ClickedOn, PICK_HAND) == 0)
            return 0x7e;
        if (CALL(Pick_IsConfirmed) == 0)
            return 0x7e;
        CALL(Hand_ToDeck, effect->player, Cursor_Index, 0);
        return 0x80;
    case 0x80:
        if (PLAYER_OF(effect->player)->hand_count == 0)
            return 0;
        CALL(Dialog_SetText, STR(0x1e, "Do you wish to return a card from your hand to the bottom of your deck?"));
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7e;
    }
    return 0;
}
