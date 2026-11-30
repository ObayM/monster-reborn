#include "../decomp.h"

/* queue/send an event: forward via 0x5bd090 when flag set, else push into a small queue at 0xa55c94 */
GAME_FN(0x598590, CDECLCALL, void, sub_598590_598590, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa577fa);
    if ((flags & 0x10) && ((((uint8_t)~GAME_VAR(uint8_t, 0xa54e5c)) ^ flags) & 1) == 0) {
        uint16_t buf[4];
        buf[1] = (uint16_t)p2;
        buf[2] = (uint16_t)p3;
        buf[0] = (uint16_t)p1;
        buf[3] = (uint16_t)(p3 >> 16);
        CALL_CDECL(0x5bd090, 0xf057, (uint32_t)(uintptr_t)buf, 8);
        return;
    }
    {
        uint32_t v = GAME_VAR(uint32_t, 0xa55c94);
        if (v & 0x8000)
            return;
        if ((v & 0xff) == 0) {
            v &= 0x81ff;
            v |= 0x100;
            GAME_VAR(uint8_t, 0xa55c96) = (uint8_t)p2;
            GAME_VAR(uint16_t, 0xa55c94) = (uint16_t)v;
            GAME_VAR(uint32_t, 0xa55ca8) = p3;
        } else {
            uint32_t idx;
            uint32_t e, c;
            if ((uint16_t)(v & 0x7f00) > 0xf00)
                idx = 0xf;
            else
                idx = (v >> 8) & 0x7f;
            GAME_VAR(uint8_t, 0xa55c96 + idx) = (uint8_t)p2;
            GAME_VAR(uint32_t, 0xa55ca8 + idx * 4) = p3;
            e = GAME_VAR(uint32_t, 0xa55c94);
            c = (((e & 0xff00) + 0x100) ^ e) & 0x7f00;
            GAME_VAR(uint16_t, 0xa55c94) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c94) ^ (uint16_t)c);
        }
        {
            uint32_t a = p1 & 1;
            uint32_t d = GAME_VAR(uint32_t, 0xa55ce8) & 0xa01f;
            uint32_t c = ((((a | 2) << 1) | a) << 11) | d;
            GAME_VAR(uint16_t, 0xa55ce8) = (uint16_t)c;
        }
    }
}
