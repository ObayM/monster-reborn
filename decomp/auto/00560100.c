#include "../decomp.h"

/* destroys all live entries in the vector at +0x60/+0x64 (8-byte {flag, obj*} items) and empties it */
GAME_FN(0x560100, THISCALL, void, sub_560100, (uint32_t *self)) {
    uint32_t *vtbl = (uint32_t *)self[0];
    CALL_THIS(vtbl[5], self, 0x7fffffff);
    char *begin = (char *)FIELD(uint32_t, self, 0x60);
    char *end = (char *)FIELD(uint32_t, self, 0x64);
    char *p;
    for (p = begin; p != end; p += 8) {
        if (*p != 0) {
            uint32_t *obj = (uint32_t *)FIELD(uint32_t, p, 4);
            if (obj != NULL) {
                CALL_THIS(obj[0] ? *(uint32_t *)obj : 0, obj, 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x64) = (uint32_t)begin;
}
