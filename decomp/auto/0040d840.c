#include "../decomp.h"

/* updates a packed 16-bit state word and forwards a derived value to the subsystem object */
GAME_FN(0x40d840, THISCALL, void, sub_40d840, (uint32_t p)) {
    uint32_t self = GAME_VAR(uint32_t, 0x5f300c);
    uint16_t w = GAME_VAR(uint16_t, 0xa5506a);

    if ((w >> 8) == 0) {
        uint16_t B, A, b0, ax1, di, bit14, ax2, dx1, X, Y;
        uint32_t local;

        GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)((w & 0xff) | 0x100);

        B = GAME_VAR(uint16_t, 0xa55072);
        A = (uint16_t)(((B ^ (uint16_t)p) & 0x7fff) ^ B);
        b0 = (uint16_t)((B ^ A) & 1);
        ax1 = (uint16_t)(A ^ b0);
        di = (uint16_t)(B ^ ax1);
        bit14 = (uint16_t)(di & 0x4000);
        ax2 = (uint16_t)(ax1 ^ bit14);
        dx1 = (uint16_t)(B ^ ax2);
        X = (uint16_t)(ax2 ^ (dx1 & 0x3fc0));
        Y = (uint16_t)(((B ^ X) & 0x3e) ^ X);

        local = (p & 0xffff0000u) | Y;
        CALL_THIS(0x41d160, self, GAME_VAR(uint32_t, 0xa5506c), (uint16_t *)&local);
    } else {
        if ((uint8_t)CALL_THIS(0x41d0c0, self) == 0) {
            GAME_VAR(uint16_t, 0xa5506a) &= 0xfffe;
        }
    }
}
