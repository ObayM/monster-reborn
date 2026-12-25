#include "../decomp.h"

/* rebuilds the vector at slot (idx+0xb) from the entries of slot (idx+7), either all of them or those whose id matches */
GAME_FN(0x466010, THISCALL, void, DeckTable_FilterList, (uint8_t *self, int32_t idx, uint32_t id)) {
    uint8_t *vec = self + (idx + 0xb) * 16;
    uint8_t *vec7 = self + (idx + 7) * 16;
    uint32_t nb = CALL(Vector_AssignRefs, FIELD(uint32_t, vec, 8), FIELD(uint32_t, vec, 8), FIELD(uint32_t, vec, 4));
    CALL_THIS(AT_Vector_DestroyRefs, vec, nb, FIELD(uint32_t, vec, 8));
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
            CALL(Vector8_InsertCopies, vec, FIELD(uint32_t, vec, 8), 1, FIELD(uint32_t, self, idx * 16 + 0x74) + off);
            i++;
            off += 0x10;
        }
    } else {
        int32_t i = (int32_t)CALL(DeckTable_FindEntry, self, idx, 7, id, 1);
        uint32_t off = (uint32_t)i << 4;
        for (;;) {
            int32_t cnt;
            uint32_t first = FIELD(uint32_t, vec7, 4);
            uint32_t r, last, elem;
            if (first == 0) cnt = 0;
            else cnt = (int32_t)(FIELD(uint32_t, vec7, 8) - first) >> 4;
            if (i >= cnt) break;
            r = CALL(Card_Frame, *(uint32_t *)FIELD(uint32_t, (uint8_t *)(FIELD(uint32_t, self, idx * 16 + 0x74) + off), 4));
            if ((r & 0xffff) != id) return;
            last = FIELD(uint32_t, vec, 8);
            elem = off + FIELD(uint32_t, self, idx * 16 + 0x74);
            if ((uint32_t)((int32_t)(FIELD(uint32_t, vec, 0xc) - last) >> 4) < 1) {
                uint32_t a, add, tot, sz, nbuf, rr;
                a = CALL(Vector_CountRefs, vec);
                if (a <= 1) add = 1;
                else add = CALL(Vector_CountRefs, vec);
                tot = CALL(Vector_CountRefs, vec) + add;
                sz = ((int32_t)tot < 0) ? 0 : tot;
                nbuf = CALL(Mem_Alloc, sz << 4);
                rr = CALL_THIS(AT_Vector_CopyArrayRefs, vec, FIELD(uint32_t, vec, 4), last, nbuf);
                CALL_THIS(AT_Vector_FillArrayRefs, vec, rr, 1, elem);
                CALL_THIS(AT_Vector_CopyArrayRefs, vec, last, FIELD(uint32_t, vec, 8), rr + 0x10);
                CALL_THIS(AT_Vector_DestroyRefs, vec, FIELD(uint32_t, vec, 4), FIELD(uint32_t, vec, 8));
                CALL(Mem_Free, FIELD(uint32_t, vec, 4));
                FIELD(uint32_t, vec, 0xc) = (tot << 4) + nbuf;
                a = CALL(Vector_CountRefs, vec);
                FIELD(uint32_t, vec, 4) = nbuf;
                FIELD(uint32_t, vec, 8) = (a + 1) * 16 + nbuf;
            } else {
                uint32_t l2;
                CALL_THIS(AT_Vector_CopyArrayRefs, vec, last, last, last + 0x10);
                l2 = FIELD(uint32_t, vec, 8);
                CALL_THIS(AT_Vector_FillArrayRefs, vec, l2, 1 - ((int32_t)(l2 - last) >> 4), elem);
                CALL(SharedRef_FillRange, last, FIELD(uint32_t, vec, 8), elem);
                FIELD(uint32_t, vec, 8) += 0x10;
            }
            i++;
            off += 0x10;
        }
    }
}
