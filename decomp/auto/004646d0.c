#include "../decomp.h"

/* destroys the 16-byte shared references between two pointers, then empties the range */
static void DestroyRange_4646d0(uint32_t begin, uint32_t end) {
    for (uint32_t ref = begin; ref != end; ref += 0x10) {
        uint32_t vtbl = *(uint32_t *)ref;
        CALL_THIS(*(uint32_t *)vtbl, ref, 0);
    }
}

/* destroys every card list (rows, all and shown, one group per iteration) and resets the sorts and totals.
 * vecs walks the end pointers of rows[i] (at self+0x28), so rows[i] is at vecs-8, all[i] at vecs+0x48
 * and shown[i] at vecs+0x88; sorts walks DeckTable.sort, with unknown_f0 just before it. */
static void ClearLists_4646d0(uint8_t *self) {
    uint8_t *vecs = self + 0x28;
    uint8_t *sorts = self + 0x100;
    int group;
    for (group = 4; group != 0; group--) {
        uint32_t begin, end;

        begin = *(uint32_t *)(vecs - 4);
        end = *(uint32_t *)vecs;
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)vecs = begin;

        begin = *(uint32_t *)(vecs + 0x4c);
        end = *(uint32_t *)(vecs + 0x50);
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)(vecs + 0x50) = begin;

        begin = *(uint32_t *)(vecs + 0x8c);
        end = *(uint32_t *)(vecs + 0x90);
        DestroyRange_4646d0(begin, end);
        *(uint32_t *)(vecs + 0x90) = begin;

        vecs += 0x10;
        *(uint32_t *)(sorts - 0x10) = 0xffffffff;
        *(uint32_t *)sorts = 0;
        sorts += 4;
    }
    for (int i = 0; i < 8; i++)
        *(uint32_t *)(self + 0x8cc + i * 4) = 0;
}

GAME_FN(0x4646d0, THISCALL, void, DeckTable_Clear, (uint8_t *self)) {
    ClearLists_4646d0(self);
}
