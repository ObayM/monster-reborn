#include "../decomp.h"

/* std::set/map-style unique insert for a tree keyed by uint32: finds the spot, calls the node insert helper, returns pair(iterator, inserted) through out */
GAME_FN(0x55f010, THISCALL, uint32_t, Tree_InsertUnique_55f010, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t flag = 0;
    uint32_t *iter;
    uint32_t *header = (uint32_t *)self[1];
    uint32_t *cur = (uint32_t *)header[1];
    uint32_t *parent = header;
    uint32_t nil;
    uint32_t goleft = 1;
    uint32_t *res;
    uint32_t **keyslot = &key;

    CALL(CritSec_Enter, &lock);
    nil = GAME_VAR(uint32_t, 0xa53708);
    if ((uint32_t)cur != nil) {
        do {
            parent = cur;
            goleft = (*key < cur[3]) ? 1 : 0;
            if (goleft) cur = (uint32_t *)cur[0];
            else cur = (uint32_t *)cur[2];
        } while ((uint32_t)cur != nil);
    }
    CALL_THIS(AT_sub_5c1ec9, &lock);

    if (*((uint8_t *)self + 8) != 0) {
        res = (uint32_t *)CALL(RBTree_InsertNode, self, keyslot, cur, parent, key);
        *(uint8_t *)&flag = 1;
        out[0] = *res;
        out[1] = flag;
        return (uint32_t)out;
    }
    iter = parent;
    if (goleft & 0xff) {
        if (parent == *(uint32_t **)self[1]) {
            res = (uint32_t *)CALL(RBTree_InsertNode, self, keyslot, cur, parent, key);
            *(uint8_t *)&flag = 1;
            out[0] = *res;
            out[1] = flag;
            return (uint32_t)out;
        }
        CALL(MapIter_Next, &iter);
    }
    if (iter[3] < *key) {
        res = (uint32_t *)CALL(RBTree_InsertNode, self, keyslot, cur, parent, key);
        *(uint8_t *)&flag = 1;
        out[0] = *res;
        out[1] = flag;
        return (uint32_t)out;
    }
    *(uint8_t *)&flag = 0;
    out[0] = (uint32_t)iter;
    out[1] = flag;
    return (uint32_t)out;
}
