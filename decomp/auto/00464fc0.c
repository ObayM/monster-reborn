#include "../decomp.h"

/* ensure the two 16-byte-element vectors at slots idx+0xb and idx+7 have capacity for at least n elements */
static void Vec16_Reserve_464fc0(uint8_t *vec, uint32_t n) {
    uint32_t cur;
    if (FIELD(uint32_t, vec, 4) == 0) {
        cur = 0;
    } else {
        cur = (uint32_t)(((int32_t)(FIELD(uint32_t, vec, 0xc) - FIELD(uint32_t, vec, 4))) >> 4);
    }
    if (cur < n) {
        uint32_t cnt = ((int32_t)n < 0) ? 0 : n;
        uint32_t nb = CALL(Mem_Alloc, cnt << 4);
        uint32_t end = FIELD(uint32_t, vec, 8);
        uint32_t src = FIELD(uint32_t, vec, 4);
        uint32_t dst = nb;
        while (src != end) {
            CALL(SharedRef_CopyArray, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        end = FIELD(uint32_t, vec, 8);
        src = FIELD(uint32_t, vec, 4);
        while (src != end) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, src, 0), 0), src, 0);
            src += 0x10;
        }
        CALL(Mem_Free, FIELD(uint32_t, vec, 4));
        FIELD(uint32_t, vec, 0xc) = (n << 4) + nb;
        uint32_t sz;
        if (FIELD(uint32_t, vec, 4) == 0) {
            sz = 0;
        } else {
            sz = (uint32_t)(((int32_t)(FIELD(uint32_t, vec, 8) - FIELD(uint32_t, vec, 4))) >> 4);
        }
        FIELD(uint32_t, vec, 4) = nb;
        FIELD(uint32_t, vec, 8) = (sz << 4) + nb;
    }
}

GAME_FN(0x464fc0, THISCALL, void, DeckTable_ReserveLists, (uint8_t *self, uint32_t idx, uint32_t n)) {
    Vec16_Reserve_464fc0(self + (idx + 0xb) * 0x10, n);
    Vec16_Reserve_464fc0(self + (idx + 7) * 0x10, n);
}
