#include "../decomp.h"

/* vector-of-16-byte-elements reserve: grows the buffer for the sub-vector at this+(idx+2)*16 */
GAME_FN(0x464810, THISCALL, void, Vec16_Reserve_464810, (uint32_t self, int32_t idx, uint32_t n)) {
    uint32_t v = (uint32_t)(idx + 2) * 16 + self;
    uint32_t cap;
    if (FIELD(uint32_t, v, 4) == 0) {
        cap = 0;
    } else {
        cap = (uint32_t)(((int32_t)(FIELD(uint32_t, v, 0xc) - FIELD(uint32_t, v, 4))) >> 4);
    }
    if (cap < n) {
        uint32_t cnt = n;
        if ((int32_t)cnt < 0) cnt = 0;
        uint32_t nb = CALL_CDECL(0x54a1d0, cnt << 4);
        uint32_t end = FIELD(uint32_t, v, 8);
        uint32_t src = FIELD(uint32_t, v, 4);
        uint32_t dst = nb;
        while (src != end) {
            CALL_CDECL(0x479450, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        end = FIELD(uint32_t, v, 8);
        src = FIELD(uint32_t, v, 4);
        while (src != end) {
            CALL_THIS(FIELD(uint32_t, src, 0) ? *(uint32_t *)FIELD(uint32_t, src, 0) : 0, src, 0);
            src += 0x10;
        }
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, v, 4));
        uint32_t old = FIELD(uint32_t, v, 4);
        FIELD(uint32_t, v, 0xc) = (n << 4) + nb;
        if (old == 0) {
            FIELD(uint32_t, v, 4) = nb;
            FIELD(uint32_t, v, 8) = nb;
            return;
        }
        uint32_t e = FIELD(uint32_t, v, 8);
        FIELD(uint32_t, v, 4) = nb;
        FIELD(uint32_t, v, 8) = ((uint32_t)(((int32_t)(e - old)) >> 4) << 4) + nb;
    }
}
