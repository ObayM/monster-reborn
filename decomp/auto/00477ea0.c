#include "../decomp.h"

/* vector-of-16-byte-elements erase(first, last): moves tail elements down, destroys the rest, updates end pointer; returns first */
GAME_FN(0x477ea0, THISCALL, uint32_t, Vec16_Erase_477ea0, (uint32_t self, uint32_t first, uint32_t last)) {
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t dst = first;
    uint32_t src = last;
    if (last != end) {
        do {
            if (dst != src) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, dst, 0), 4), dst);
                if (FIELD(uint32_t, src, 8) != 0) {
                    FIELD(uint32_t, dst, 8) = src;
                    FIELD(uint32_t, dst, 0xc) = FIELD(uint32_t, src, 0xc);
                    FIELD(uint32_t, FIELD(uint32_t, src, 0xc), 8) = dst;
                    FIELD(uint32_t, src, 0xc) = dst;
                }
                FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
            }
            dst += 0x10;
            src += 0x10;
        } while (src != end);
    }
    end = FIELD(uint32_t, self, 8);
    {
        uint32_t p = dst;
        while (p != end) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
            p += 0x10;
        }
    }
    FIELD(uint32_t, self, 8) = dst;
    return first;
}
