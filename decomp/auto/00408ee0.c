#include "../decomp.h"

/* per-frame state step: builds packed words from globals, updates a table entry and calls the writer */
GAME_FN(0x408ee0, CDECLCALL, void, sub_408ee0, (void)) {
    uint32_t w = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t l18 = (w >> 1) & 0x7f;
    uint32_t ebx = w & 1;
    uint32_t l1c = CALL(Card_FindLocation, w >> 8);
    uint32_t l10 = l1c >> 16;
    uint32_t d = GAME_VAR(uint32_t, Event_Arg2) & 0xffff;
    uint32_t l8 = d & 1;
    uint32_t lc = d >> 8;
    uint32_t l4 = GAME_VAR(uint16_t, Event_Arg3);
    uint32_t l14 = (d >> 1) & 0x7f;
    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7f;

    if (state == 0) {
        if ((uint8_t)CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c)) != 0)
            return;
        if ((l1c & 0xff) == ebx && ((l1c >> 8) & 0xff) == l18) {
            uint32_t *p = (uint32_t *)CALL(Card_At, ebx, l18, l10);
            uint32_t v = *p;
            uint32_t ecx = ((l4 & 1) << 22) | (v & 0xff1fffff);
            uint32_t r;
            *p = ecx;
            if (l18 == 0xb) {
                *p = ((l4 & 0x30) << 15) | (ecx & 0xffe7ffff);
            }
            if ((int32_t)l14 >= 0xb && (int32_t)l14 <= 0xd) {
                *p &= 0xffe7bfff;
            }
            CALL(Card_Copy, 0xa558b0, p);
            if (l14 == 0xb) {
                lc = GAME_VAR(uint8_t, Player_HandCount + (l8 & 1) * 3396);
            }
            {
                uint32_t t = ((((l10 & 0xff) << 5) | (l18 & 0x1f)) << 1) |
                             ((((ebx ^ l18) & 1) ^ l18) & 0xc001);
                l18 = (l18 & 0xffff0000) | (t & 0xffff);
            }
            {
                uint32_t a = l18 & 0xffff;
                r = CALL(Card_IsInDefense, a & 1, (a >> 1) & 0x1f, (a >> 6) & 0xff);
                uint32_t t = ((r & 1) << 14) | (l18 & 0xbfff);
                l18 = (l18 & 0xffff0000) | (t & 0xffff);
            }
            {
                uint32_t a = l18 & 0xffff;
                r = CALL(Card_IsFaceUp, a & 1, (a >> 1) & 0x1f, (a >> 6) & 0xff);
                uint32_t t = (r << 15) | (l18 & 0x7fff);
                l18 = (l18 & 0xffff0000) | (t & 0xffff);
            }
            {
                uint32_t t = ((((lc & 0xff) << 5) | (l14 & 0x1f)) << 1) |
                             ((((l8 ^ l1c) & 1) ^ l1c) & 0xc001);
                l1c = (l1c & 0xffff0000) | (t & 0xffff);
            }
            {
                uint32_t a = l18 & 0xffff;
                CALL(Card_TakeAway, a & 1, (a >> 1) & 0x1f, l10);
            }
            {
                uint32_t u;
                uint32_t a;
                if (l14 == 0xf)
                    u = 0;
                else
                    u = (l1c >> 6) & 0xff;
                if (l4 & 0x80)
                    u = 0x80;
                a = l1c & 0xffff;
                CALL(Card_PutAt, a & 1, (a >> 1) & 0x1f, u, 0xa558b0);
            }
            {
                uint32_t a = l1c & 0xffff;
                r = CALL(Card_IsInDefense, a & 1, (a >> 1) & 0x1f, (a >> 6) & 0xff);
                uint32_t t = ((r & 1) << 14) | (l1c & 0xbfff);
                l1c = (l1c & 0xffff0000) | (t & 0xffff);
            }
            {
                uint32_t a = l1c & 0xffff;
                r = CALL(Card_IsFaceUp, a & 1, (a >> 1) & 0x1f, (a >> 6) & 0xff);
                uint32_t t = (r << 15) | (l1c & 0x7fff);
                l1c = (l1c & 0xffff0000) | (t & 0xffff);
            }
            CALL(Command_ShowCardMove, GAME_VAR(uint32_t, Card_Moving) & 0xfff, &l18, &l1c);
            {
                uint32_t s = GAME_VAR(uint32_t, Command_State);
                GAME_VAR(uint32_t, Command_State) = s ^ (((s + 1) ^ s) & 0x7f);
            }
            return;
        }
    } else {
        if (state != 1)
            return;
        if ((uint8_t)CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c)) != 0)
            return;
    }
    GAME_VAR(uint32_t, Command_State) &= 0xffffbfff;
}
