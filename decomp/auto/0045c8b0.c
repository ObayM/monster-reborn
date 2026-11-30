#include "../decomp.h"

/* eases each entry of two 8-byte-stride arrays 3/4 of the way toward targets from sub_45c590, with a +0x20/-0x20 offset for the selected one */
GAME_FN(0x45c8b0, CDECLCALL, void, sub_45c8b0, (void)) {
    uint32_t sel = 0xffffffffu;
    uint32_t selIdx = 0xffffffffu;
    uint32_t buf[4];
    uint32_t i;
    uint32_t pcount = 0x5f32c8;
    uint32_t parr = 0x5f32ac;

    if (GAME_VAR(uint32_t, 0x5f2fdc) != 0) {
        uint16_t *p = (uint16_t *)CALL_THIS(0x418b50, GAME_VAR(uint32_t, 0x5f2fdc), buf);
        uint16_t v = *p;
        if ((v & 0x3e) == 0x16) {
            sel = v & 1;
            selIdx = (v >> 6) & 0xff;
        }
    }
    i = 0;
    do {
        int32_t j = 0;
        if (GAME_VAR(int32_t, pcount) > 0) {
            do {
                int32_t *e = (int32_t *)(GAME_VAR(uint32_t, parr) + (uint32_t)j * 8);
                uint64_t r = ((uint64_t (__attribute__((cdecl)) *)(uint32_t, uint32_t))0x45c590)(i, (uint32_t)j);
                int32_t x = (int32_t)(uint32_t)r;
                int32_t y = (int32_t)(uint32_t)(r >> 32);
                int32_t t;
                if (i == sel && (uint32_t)j == selIdx) {
                    uint32_t b = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1;
                    int32_t d = (sel != b) ? (int32_t)0xffffffc0 : 0;
                    y = y + d + 0x20;
                }
                t = (*e - x) * 3;
                *e = ((t + ((t >> 31) & 3)) >> 2) + x;
                t = (e[1] - y) * 3;
                e[1] = ((t + ((t >> 31) & 3)) >> 2) + y;
                j++;
            } while (j < GAME_VAR(int32_t, pcount));
        }
        parr += 0x10;
        i++;
        pcount += 4;
    } while ((int32_t)parr < 0x5f32cc);
}
