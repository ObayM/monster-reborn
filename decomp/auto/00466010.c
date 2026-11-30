#include "../decomp.h"

/* rebuilds the vector at slot (idx+0xb) from the entries of slot (idx+7), either all of them or those whose id matches */
GAME_FN(0x466010, THISCALL, void, sub_466010_466010, (uint8_t *self, int32_t idx, uint32_t id)) {
    uint8_t *vec = self + (idx + 0xb) * 16;
    uint8_t *vec7 = self + (idx + 7) * 16;
    uint32_t nb = CALL_CDECL(0x4793d0, FIELD(uint32_t, vec, 8), FIELD(uint32_t, vec, 8), FIELD(uint32_t, vec, 4));
    CALL_THIS(0x478450, vec, nb, FIELD(uint32_t, vec, 8));
    FIELD(uint32_t, vec, 8) = nb;
    if (id == 0xffffffff) {
        int32_t i = 0;
        uint32_t off = 0;
        for (;;) {
            int32_t cnt;
            uint32_t first = FIELD(uint32_t, vec7, 4);
            if (first == 0) cnt = 0;
            else cnt = (int32_t)(FIELD(uint32_t, vec7, 8) - first) >> 4;
            if (i >= cnt) break;
            CALL_THIS(0x478670, vec, FIELD(uint32_t, vec, 8), 1, FIELD(uint32_t, self, idx * 16 + 0x74) + off);
            i++;
            off += 0x10;
        }
    } else {
        int32_t i = (int32_t)CALL_THIS(0x465c40, self, idx, 7, id, 1);
        uint32_t off = (uint32_t)i << 4;
        for (;;) {
            int32_t cnt;
            uint32_t first = FIELD(uint32_t, vec7, 4);
            uint32_t r, last, elem;
            if (first == 0) cnt = 0;
            else cnt = (int32_t)(FIELD(uint32_t, vec7, 8) - first) >> 4;
            if (i >= cnt) break;
            r = CALL_CDECL(0x402740, *(uint32_t *)FIELD(uint32_t, (uint8_t *)(FIELD(uint32_t, self, idx * 16 + 0x74) + off), 4));
            if ((r & 0xffff) != id) return;
            last = FIELD(uint32_t, vec, 8);
            elem = off + FIELD(uint32_t, self, idx * 16 + 0x74);
            if ((uint32_t)((int32_t)(FIELD(uint32_t, vec, 0xc) - last) >> 4) < 1) {
                uint32_t a, add, tot, sz, nbuf, rr;
                a = CALL_THIS(0x544320, vec);
                if (a <= 1) add = 1;
                else add = CALL_THIS(0x544320, vec);
                tot = CALL_THIS(0x544320, vec) + add;
                sz = ((int32_t)tot < 0) ? 0 : tot;
                nbuf = CALL_CDECL(0x54a1d0, sz << 4);
                rr = CALL_THIS(0x478130, vec, FIELD(uint32_t, vec, 4), last, nbuf);
                CALL_THIS(0x479230, vec, rr, 1, elem);
                CALL_THIS(0x478130, vec, last, FIELD(uint32_t, vec, 8), rr + 0x10);
                CALL_THIS(0x478450, vec, FIELD(uint32_t, vec, 4), FIELD(uint32_t, vec, 8));
                CALL_CDECL(0x54a2d0, FIELD(uint32_t, vec, 4));
                FIELD(uint32_t, vec, 0xc) = (tot << 4) + nbuf;
                a = CALL_THIS(0x544320, vec);
                FIELD(uint32_t, vec, 4) = nbuf;
                FIELD(uint32_t, vec, 8) = (a + 1) * 16 + nbuf;
            } else {
                uint32_t l2;
                CALL_THIS(0x478130, vec, last, last, last + 0x10);
                l2 = FIELD(uint32_t, vec, 8);
                CALL_THIS(0x479230, vec, l2, 1 - ((int32_t)(l2 - last) >> 4), elem);
                CALL_CDECL(0x5444c0, last, FIELD(uint32_t, vec, 8), elem);
                FIELD(uint32_t, vec, 8) += 0x10;
            }
            i++;
            off += 0x10;
        }
    }
}
