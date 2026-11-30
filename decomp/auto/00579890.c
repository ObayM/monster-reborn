#include "../decomp.h"

/* clears the lowest set bit of the low byte of the flag word at 0xa55c94, or sends message 0xf058 if the 0xa577fa and 0xa54e5c bytes differ in bit 0 */
GAME_FN(0x579890, CDECLCALL, void, sub_579890, (void)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa55c94);
    if ((v & 0x8000) == 0) {
        uint8_t a = GAME_VAR(uint8_t, 0xa577fa);
        if ((a & 0x10) && (((GAME_VAR(uint8_t, 0xa54e5c) ^ a) & 1) != 0)) {
            uint32_t local = 0;
            CALL_CDECL(0x5bd090, 0xf058, &local, 2);
            return;
        }
        {
            uint8_t lo = GAME_VAR(uint8_t, 0xa55c94);
            uint32_t x = ((v - 1) ^ lo) & 0xff;
            GAME_VAR(uint16_t, 0xa55c94) ^= (uint16_t)x;
        }
    }
}
