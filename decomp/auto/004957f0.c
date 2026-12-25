#include "../decomp.h"

/* std::set-style unique insert: finds the insert position for *key and returns pair<iterator,bool> through out */
GAME_FN(0x4957f0, THISCALL, void, Tree_InsertUnique_4957f0, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lk = 0;
    uint32_t it;
    uint32_t *hdr = (uint32_t *)self[1];
    uint32_t nil;
    uint32_t *esi = (uint32_t *)hdr[1];
    uint32_t *edi = hdr;
    int less = 1;
    uint32_t *r;
    uint32_t k;

    CALL(CritSec_Enter, &lk);
    nil = GAME_VAR(uint32_t, 0x5f3514);
    if ((uint32_t)esi != nil) {
        k = *key;
        do {
            edi = esi;
            less = (k < edi[3]);
            if (less)
                esi = (uint32_t *)edi[0];
            else
                esi = (uint32_t *)edi[2];
        } while ((uint32_t)esi != nil);
    }
    CALL_THIS(AT_sub_5c1ec9, &lk);

    if (FIELD(uint8_t, self, 8) != 0) {
        r = (uint32_t *)CALL(RBTree_Insert_496050, self, &key, esi, edi, key);
        out[0] = *r;
        out[1] = 1;
        return;
    }
    it = (uint32_t)edi;
    if (less) {
        if (edi == *(uint32_t **)self[1]) {
            r = (uint32_t *)CALL(RBTree_Insert_496050, self, &key, esi, edi, key);
            out[0] = *r;
            out[1] = 1;
            return;
        }
        CALL(Previous_0x4963a0, &it);
    }
    if (((uint32_t *)it)[3] < *key) {
        r = (uint32_t *)CALL(RBTree_Insert_496050, self, &key, esi, edi, key);
        out[0] = *r;
        out[1] = 1;
        return;
    }
    out[0] = it;
    out[1] = 0;
}
