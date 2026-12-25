#include "../pixels.h"

/* std::set-style unique insert: finds the insert position for *key and returns pair<iterator,bool> through out */
GAME_FN(0x4957f0, THISCALL, void, ComMap_Insert, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *hdr = (uint32_t *)self[1];
    uint32_t *pos = (uint32_t *)hdr[1];     /* node being looked at, nil when the search ends */
    uint32_t *parent = hdr;                 /* node the new key would hang under */
    int before_parent = 1;                  /* the key sorts before *parent */
    uint32_t nil;
    uint32_t new_key;
    uint32_t it;
    uint32_t *node;

    CALL(CritSec_Enter, &lock);
    nil = ComMap_Nil;
    if ((uint32_t)pos != nil) {
        new_key = *key;
        do {
            parent = pos;
            before_parent = new_key < parent[3];
            pos = (uint32_t *)(before_parent ? parent[0] : parent[2]);
        } while ((uint32_t)pos != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (FIELD(uint8_t, self, 8) != 0) {
        node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
        out[0] = *node;
        out[1] = 1;
        return;
    }
    it = (uint32_t)parent;
    if (before_parent) {
        if (parent == *(uint32_t **)self[1]) {
            node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
            out[0] = *node;
            out[1] = 1;
            return;
        }
        CALL(Previous_0x4963a0, &it);
    }
    if (((uint32_t *)it)[3] < *key) {
        node = (uint32_t *)CALL(ComMap_InsertNode, self, &key, pos, parent, key);
        out[0] = *node;
        out[1] = 1;
        return;
    }
    out[0] = it;
    out[1] = 0;
}
