#include "../pixels.h"

/* runs the node insert helper and reports a fresh entry in the out pair */
static uint32_t *Insert_New(uint32_t *self, uint32_t **keyslot, uint32_t *cur, uint32_t *parent, uint32_t *key, uint32_t *out) {
    uint32_t *node = (uint32_t *)CALL(SoundSet_InsertNode, self, keyslot, cur, parent, key);
    out[0] = *node;
    out[1] = 1;
    return out;
}

/* std::set-style insert: finds the position under the lock, then either inserts the key or reports the equal entry already there */
GAME_FN(0x55f010, THISCALL, uint32_t, SoundSet_Insert, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock = 0;
    uint32_t *header = (uint32_t *)self[1];
    uint32_t *cur = (uint32_t *)header[1];
    uint32_t *parent = header;
    int go_left = 1;

    CALL(CritSec_Enter, &lock);
    uint32_t *nil = (uint32_t *)Sound_SetNil;
    while (cur != nil) {
        parent = cur;
        go_left = *key < cur[3];
        cur = go_left ? (uint32_t *)cur[0] : (uint32_t *)cur[2];
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (FIELD(uint8_t, self, 8) != 0)
        return (uint32_t)Insert_New(self, &key, cur, parent, key, out);

    uint32_t *iter = parent;
    if (go_left) {
        if (parent == *(uint32_t **)self[1])
            return (uint32_t)Insert_New(self, &key, cur, parent, key, out);
        CALL(SoundSetIterator_Next, &iter);
    }
    if (iter[3] < *key)
        return (uint32_t)Insert_New(self, &key, cur, parent, key, out);
    out[0] = (uint32_t)iter;
    out[1] = 0;
    return (uint32_t)out;
}
