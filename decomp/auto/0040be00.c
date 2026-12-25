#include "../cards.h"

/* shows the event's message in a dialog, and ends the command once the duel screen has no panel for it */
GAME_FN(0x40be00, CDECLCALL, uint32_t, Command_ShowDialog, (void)) {
    char buf[256];
    uint32_t message = Event_Arg2 & 0xffff;
    uint32_t kind = Event_Arg1;
    uint32_t arg = Event_Arg3;

    if (STEP == 0) {
        NEXT_STEP();

        if (message >= 0xa9 && message <= 0xcb) {
            CALL(Text_Copy, buf, message);
            CALL(Text_Append, buf, STR(0x5eb5d8, "<BR>"));
            CALL(Text_Append, buf, 0xcc);
            CALL(Dialog_SetText, buf);
        } else if (message == 0x8c) {
            uint32_t name = CALL(Card_Name, CALL(Card_FromKind, arg));
            CALL(Format_ExpandString, buf, 0x8c, name);
            CALL(Dialog_SetText, buf);
        } else {
            CALL(Dialog_SetText, message);
        }

        if (kind == 8) {
            Question_Arg2 |= (arg >> 8) & 1;
            Discard_Left = (Discard_Left & ~0xffu) | (arg & 0xff);
        }

        YES_OR_NO(kind, arg);
        CALL(Dialog_Run);
    }

    void *panel = FIELD(void *, DuelField_Instance, 0x1308);
    if (!panel || !FIELD(uint8_t, panel, 4)) END_COMMAND();
    return (uint32_t)panel;
}
