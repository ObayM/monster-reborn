#include "../decomp.h"

/* processes a 16-bit code word from the Event_Arg2/Event_Arg1/Event_Arg3 globals, updating message buffers and Command_State flags */
GAME_FN(0x40be00, CDECLCALL, uint32_t, sub_40be00, (void)) {
    uint8_t buf[256];
    uint32_t flags = GAME_VAR(uint32_t, Command_State);
    uint32_t code = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t di = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t si = (uint32_t)GAME_VAR(uint16_t, Event_Arg3);

    if ((flags & 0x7fu) == 0) {
        flags = flags ^ (((flags + 1u) ^ flags) & 0x7fu);
        GAME_VAR(uint32_t, Command_State) = flags;

        if ((int32_t)code >= 0xa9 && (int32_t)code <= 0xcb) {
            CALL(Text_Copy, (uint32_t)(uintptr_t)buf, code);
            CALL(Text_Append, (uint32_t)(uintptr_t)buf, STR(0x5eb5d8, "<BR>"));
            CALL(Text_Append, (uint32_t)(uintptr_t)buf, 0xcc);
            CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
        } else if (code == 0x8cu) {
            uint32_t v = CALL(Card_FromKind, si);
            v = CALL(Card_Name, v);
            CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x8cu, v);
            CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
        } else {
            CALL(Dialog_SetText, code);
        }

        if (di == 8u) {
            uint32_t v = GAME_VAR(uint32_t, Discard_Left);
            uint16_t bit = (uint16_t)((si >> 8) & 1u);
            GAME_VAR(uint16_t, Question_Arg2) = (uint16_t)(GAME_VAR(uint16_t, Question_Arg2) | bit);
            GAME_VAR(uint32_t, Discard_Left) = v ^ ((v ^ si) & 0xffu);
        }

        CALL(Dialog_SetKind, di, si);
        CALL(Dialog_Run);
        flags = GAME_VAR(uint32_t, Command_State);
    }

    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t p = *(uint32_t *)(uintptr_t)(obj + 0x1308);
        if (p == 0 || *(uint8_t *)(uintptr_t)(p + 4) == 0) {
            flags &= ~0x4000u;
            GAME_VAR(uint32_t, Command_State) = flags;
        }
        return p;
    }
}
