#include "../decomp.h"

/* std::map<uint,...>::insert (unique key): finds the insert position under a lock guard, then inserts via 0x4acc60 or returns the existing node; fills pair<iterator,bool> */
GAME_FN(0x4ac3a0, THISCALL, void, Map_InsertUnique_4ac3a0, (uint32_t self, uint32_t *out, uint32_t *key)) {
    uint32_t guard = 0;
    uint32_t iter;
    uint32_t second = 0;
    uint32_t *head = FIELD(uint32_t *, self, 4);
    uint32_t *cur = (uint32_t *)head[1];
    uint32_t *par = head;
    uint32_t *nil;
    uint32_t less = 1;
    uint32_t r;

    CALL_THIS(0x5c1e2d, &guard);
    nil = GAME_VAR(uint32_t *, 0x5f6d88);
    if (cur != nil) {
        do {
            par = cur;
            less = (*key < par[3]) ? 1 : 0;
            if (less) {
                cur = (uint32_t *)par[0];
            } else {
                cur = (uint32_t *)par[2];
            }
        } while (cur != nil);
    }
    CALL_THIS(0x5c1ec9, &guard);

    if (FIELD(uint8_t, self, 8) != 0) {
        r = CALL_THIS(0x4acc60, self, &key, cur, par, key);
        out[0] = *(uint32_t *)r;
        ((uint8_t *)&second)[0] = 1;
        out[1] = second;
        return;
    }
    iter = (uint32_t)par;
    if ((less & 0xff) != 0) {
        uint32_t *h = FIELD(uint32_t *, self, 4);
        if (par == (uint32_t *)h[0]) {
            r = CALL_THIS(0x4acc60, self, &key, cur, par, key);
            out[0] = *(uint32_t *)r;
            ((uint8_t *)&second)[0] = 1;
            out[1] = second;
            return;
        }
        CALL_THIS(0x4acf80, &iter);
    }
    if (((uint32_t *)iter)[3] < *key) {
        r = CALL_THIS(0x4acc60, self, &key, cur, par, key);
        out[0] = *(uint32_t *)r;
        ((uint8_t *)&second)[0] = 1;
        out[1] = second;
        return;
    }
    ((uint8_t *)&second)[0] = 0;
    out[0] = iter;
    out[1] = second;
}
