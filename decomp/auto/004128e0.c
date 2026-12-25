#include "../decomp.h"

/* std::map<uint,...>::insert(unique): finds the insert position for *key, returns pair<iterator,bool> via out.
 * The tree header holds leftmost, root and rightmost at [0],[1],[2]; a node holds left, parent, right and the key. */
GAME_FN(0x4128e0, THISCALL, uint32_t *, DwordMap_InsertUnique, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t slot[3] = {0, 0, 0};   /* iterator for DwordMap_Prev, lock argument for CritSec_Enter, inserted flag */
    uint32_t *header = (uint32_t *)self[1];
    uint32_t *parent, *where, *inserted, *nil;
    uint32_t goes_left;

    parent = header;
    goes_left = 1;
    where = (uint32_t *)header[1];
    CALL(CritSec_Enter, (uint32_t)&slot[1]);
    nil = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    if (where != nil) {
        uint32_t k = *key;
        do {
            parent = where;
            goes_left = (k < parent[3]) ? 1 : 0;
            if (goes_left) where = (uint32_t *)parent[0];
            else where = (uint32_t *)parent[2];
        } while (where != nil);
    }
    CALL(CritSec_Leave);
    if (FIELD(uint8_t, self, 8) != 0) {
        inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
        ((uint8_t *)&slot[2])[0] = 1;
        out[0] = *inserted;
        out[1] = slot[2];
        return out;
    }
    {
        uint32_t *prev = parent;
        slot[0] = (uint32_t)parent;
        if (goes_left) {
            if (parent == *(uint32_t **)self[1]) {
                inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
                ((uint8_t *)&slot[2])[0] = 1;
                out[0] = *inserted;
                out[1] = slot[2];
                return out;
            }
            CALL(DwordMap_Prev, &slot[0]);
            prev = (uint32_t *)slot[0];
        }
        if (prev[3] < *key) {
            inserted = (uint32_t *)CALL(DwordMap_InsertAt, self, &key, where, parent, key);
            ((uint8_t *)&slot[2])[0] = 1;
            out[0] = *inserted;
            out[1] = slot[2];
            return out;
        }
        ((uint8_t *)&slot[2])[0] = 0;
        out[0] = (uint32_t)prev;
        out[1] = slot[2];
        return out;
    }
}
