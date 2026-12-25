#include "../decomp.h"

/* checks a state byte: posts card events when 0x7f, or selects/formats a card message when 0x80 */
GAME_FN(0x58e3a0, CDECLCALL, uint32_t, sub_58e3a0, (uint32_t param_1))
{
    uint8_t mode = GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x7f) {
        uint16_t w1, w2;
        uint32_t p1, val, r2;
        if (GAME_VAR(uint16_t, 0xa558b4) == 0)
            return 0;
        if (CALL(CardBank_FindAndPost, *(uint8_t *)(param_1 + 2) & 1u, 0x2eau) == 0)
            return 0;
        w1 = *(uint16_t *)(param_1 + 2);
        p1 = ((uint32_t)w1 << 15) | 0x1fu;
        val = *(uint8_t *)(Player_HandCount + (uint32_t)(w1 & 1u) * 0xd44u);
        CALL(Event_Post_5b9170, p1, 0x2eau, val, 0u);
        w2 = *(uint16_t *)(param_1 + 2);
        r2 = CALL(Event_Post_5b9170, ((uint32_t)(w2 & 1u) << 15) | 0x60u, 0u, 0u, 0u);
        return r2 & 0xffff0000u;
    }

    if (mode == 0x80) {
        uint32_t rsel = CALL(Selection_Build, *(uint8_t *)(param_1 + 2) & 1u, 0x4d8u, 0u);
        if (rsel == 0)
            return 0;
        {
            uint8_t flags = GAME_VAR(uint8_t, Duel_Seats);
            uint32_t sh = ((uint32_t)(flags >> 1) & 3u) >> (*(uint8_t *)(param_1 + 2) & 1u);
            if (sh & 1u) {
                GAME_VAR(uint16_t, 0xa558b4) = 1;
                return (rsel & 0xffff0000u) | 0x7fu;
            }
            {
                uint8_t buf[0x100];
                uint32_t id = CALL(Card_FromKind, 0x2eau);
                uint32_t s = CALL(Card_Name, id);
                uint32_t r;
                CALL(Format_ExpandString, (uint32_t)(uintptr_t)buf, 0x41u, s);
                CALL(sub_5bf800, (uint32_t)(uintptr_t)buf);
                r = CALL(SetGlobalPair_5bf9a0, 1u, 0u);
                return (r & 0xffff0000u) | 0x7fu;
            }
        }
    }

    return ((uint32_t)mode - 0x80u) & 0xffff0000u;
}
