#include "../decomp.h"

GAME_FN(0x5a91f0, CDECLCALL, uint32_t, Ask_DiscardCost, (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4, uint32_t param5)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t mode = (state & 0xffffu) >> 9;

    if (mode == 0) {
        uint32_t old = Discard_Left;
        uint32_t mask = (old ^ param2) & 0xffu;
        Discard_Left = old ^ mask;
    } else if (mode == 1) {
        uint32_t v = ((uint32_t)Duel_Seats >> 1) & 3u;
        uint32_t bit = (v >> (param1 & 0x1fu)) & 1u;
        if (bit == 0) {
            CALL(Cursor_Set, param1, 0xb, 0);
            CALL(Dialog_SetText, 0xeb);
            CALL(Dialog_SetKind, 8, 0);
            state = GAME_VAR(uint32_t, ADDR(Question_State));
        } else if ((GAME_VAR(uint8_t, ADDR(Discard_Left)) & 0xffu) != 0) {
            uint32_t r = CALL(Cpu_PickDiscardOf, param1, param3, param4, param5);
            CALL(Hand_Use, param1, r);
            uint32_t old = Discard_Left;
            uint32_t mask = ((old - 1u) ^ old) & 0xffu;
            Discard_Left = old ^ mask;
            return 0;
        }
    } else {
        return 1;
    }

    Question_State =
        (uint16_t)((((state & 0xfe00u) + 0x200u) ^ (state & 0x1ffu)));
    return 0;
}
