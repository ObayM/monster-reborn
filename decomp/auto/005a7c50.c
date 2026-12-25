#include "../decomp.h"

GAME_FN(0x5a7c50, CDECLCALL, uint32_t, Standby_AskMilla, (uint32_t param_1)) {
    uint32_t t = (uint32_t)((GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u);
    if ((t >> (param_1 & 31u)) & 1u)
        return 1;

    uint32_t val = GAME_VAR(uint32_t, Duel_ListState);
    if ((val & 0x7f00u) <= 0x400u) {
        uint32_t col = (param_1 & 1u) * 0xd44u;
        for (;;) {
            uint32_t esi = (val >> 8) & 0x7fu;
            uint32_t entry = *(const uint32_t *)(uintptr_t)(Place_Card + esi * 0x90u + col);
            uint32_t edi = entry & 0xfffu;

            if ((uint16_t)CALL(Card_Kind, edi) == 0x243u) {
                if (CALL(Place_CanUseFaceUp, param_1, esi, edi) != 0) {
                    uint32_t w = (uint32_t)(*(const uint16_t *)(uintptr_t)(Place_Card + esi * 0x90u + col)) & 0xfffu;
                    uint32_t a = CALL(Card_Name, w);
                    uint8_t *dst = (uint8_t *)guest_frame() + 0x10;
                    CALL(Format_ExpandString, (uint32_t)(uintptr_t)dst, 0xfau, a);
                    CALL(Dialog_SetText, (uint32_t)(uintptr_t)dst);
                    CALL(Dialog_SetKind, 1, 0);

                    uint32_t cur = GAME_VAR(uint32_t, Duel_ListState);
                    uint16_t x = (uint16_t)((((cur & 0xff00u) + 0x500u) ^ cur) & 0x7f00u);
                    GAME_VAR(uint16_t, Duel_ListState) ^= x;
                    return 0;
                }
            }

            {
                uint32_t cur = GAME_VAR(uint32_t, Duel_ListState);
                uint16_t x = (uint16_t)((((cur & 0xff00u) + 0x100u) ^ cur) & 0x7f00u);
                GAME_VAR(uint16_t, Duel_ListState) ^= x;
            }
            val = GAME_VAR(uint32_t, Duel_ListState);
            if ((val & 0x7f00u) > 0x400u)
                return 1;
        }
    } else {
        uint32_t e = ((val >> 8) & 0x7fu) - 5u;
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            uint32_t col = (param_1 & 1u) * 0xd44u;
            uint32_t entry = *(const uint32_t *)(uintptr_t)(Place_Card + e * 0x90u + col);
            uint32_t arg2 = ((entry >> 24) & 0x7fu) * 2u + ((entry >> 12) & 1u);
            uint32_t tmp = ((param_1 << 15) | (e & 0x1fu)) | 0x20u;
            uint32_t arg1 = (tmp << 16) | (entry & 0xfffu);
            CALL(Effect_QueueAlways, arg1, arg2);
            val = GAME_VAR(uint32_t, Duel_ListState);
        }
        {
            uint16_t x = (uint16_t)((((val & 0xff00u) - 0x301u) ^ val) & 0x7f00u);
            GAME_VAR(uint16_t, Duel_ListState) ^= x;
        }
        {
            uint32_t chk = GAME_VAR(uint32_t, Duel_ListState) & 0x7f00u;
            return (chk > 0x400u) ? 1u : 0u;
        }
    }
}
