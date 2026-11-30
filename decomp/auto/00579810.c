#include "../decomp.h"

/* per-tick counter step on the byte at 0xa55c94; sends message 0xf058 when the flag bits differ */
GAME_FN(0x579810, CDECLCALL, void, sub_579810_579810, (void)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa55c94);
    if ((v & 0x8000) == 0) {
        uint8_t a = GAME_VAR(uint8_t, 0xa577fa);
        if ((a & 0x10) != 0 && (((GAME_VAR(uint8_t, 0xa54e5c) ^ a) & 1) != 0)) {
            uint32_t local = 1;
            CALL_CDECL(0x5bd090, 0xf058, &local, 2);
            return;
        }
        uint8_t lo = (uint8_t)v;
        uint8_t x = (uint8_t)((v + 1) ^ lo);
        GAME_VAR(uint16_t, 0xa55c94) ^= (uint16_t)x;
        if (lo == 0) {
            GAME_VAR(uint16_t, 0xa55c94) &= 0x80ff;
            GAME_VAR(uint16_t, 0xa55ce8) &= 0xdfff;
        }
    }
}
