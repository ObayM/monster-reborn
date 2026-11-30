#include "../decomp.h"

/* clears a vector of 8-byte entries (flag byte + owned object pointer): calls vtable[0x14] with 0x7fffffff, destroys owned objects, then sets end = begin */
GAME_FN(0x40ee40, THISCALL, void, sub_40ee40_40ee40, (void *self)) {
    uint32_t vt = FIELD(uint32_t, self, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x14), self, 0x7fffffff);
    char *begin = FIELD(char *, self, 0x60);
    char *end = FIELD(char *, self, 0x64);
    char *p;
    for (p = begin; p != end; p += 8) {
        if (*p != 0) {
            uint32_t obj = FIELD(uint32_t, p, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        }
    }
    FIELD(char *, self, 0x64) = begin;
}
