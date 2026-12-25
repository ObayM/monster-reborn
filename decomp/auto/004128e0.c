#include "../decomp.h"

/* std::map<uint,...>::insert(unique): finds the insert position for *key, returns pair<iterator,bool> via out */
GAME_FN(0x4128e0, THISCALL, uint32_t *, Map_InsertUnique_4128e0, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t loc[3] = {0, 0, 0};
    uint32_t *edi, *esi, *ret, *nil;
    uint32_t bl;
    uint32_t *head = (uint32_t *)self[1];

    edi = head;
    bl = 1;
    esi = (uint32_t *)head[1];
    CALL(CritSec_Enter, (uint32_t)&loc[1]);
    nil = GAME_VAR(uint32_t *, 0x5f2fc0);
    if (esi != nil) {
        uint32_t k = *key;
        do {
            edi = esi;
            bl = (k < edi[3]) ? 1 : 0;
            if (bl) esi = (uint32_t *)edi[0];
            else esi = (uint32_t *)edi[2];
        } while (esi != nil);
    }
    CALL(sub_5c1ec9);
    if (FIELD(uint8_t, self, 8) != 0) {
        ret = (uint32_t *)CALL(RBTree_Insert_412e00, self, &key, esi, edi, key);
        ((uint8_t *)&loc[2])[0] = 1;
        out[0] = *ret;
        out[1] = loc[2];
        return out;
    }
    {
        uint32_t *cur = edi;
        loc[0] = (uint32_t)edi;
        if (bl) {
            if (edi == *(uint32_t **)self[1]) {
                ret = (uint32_t *)CALL(RBTree_Insert_412e00, self, &key, esi, edi, key);
                ((uint8_t *)&loc[2])[0] = 1;
                out[0] = *ret;
                out[1] = loc[2];
                return out;
            }
            CALL(MapIter_Decrement_4136f0, &loc[0]);
            cur = (uint32_t *)loc[0];
        }
        if (cur[3] < *key) {
            ret = (uint32_t *)CALL(RBTree_Insert_412e00, self, &key, esi, edi, key);
            ((uint8_t *)&loc[2])[0] = 1;
            out[0] = *ret;
            out[1] = loc[2];
            return out;
        }
        ((uint8_t *)&loc[2])[0] = 0;
        out[0] = (uint32_t)cur;
        out[1] = loc[2];
        return out;
    }
}
