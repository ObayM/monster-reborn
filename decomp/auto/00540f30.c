#include "../decomp.h"

/* releases buffer/handle resources held by an object; returns result of the CRT call if a pointer at +4 was set, else 0 */
GAME_FN(0x540f30, THISCALL, uint32_t, sub_540f30_540f30, (uint32_t *self)) {
    uint32_t r;
    char *b = (char *)self;
    if (self[1] != 0) {
        r = CALL_CDECL(0x5c52ba, self[1]);
        self[1] = 0;
        return r;
    }
    if (b[0x27] != 0) {
        self[2] = 0;
        self[3] = 0;
        self[4] = 0;
        b[0x27] = 0;
    }
    if (self[2] != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1a0), self[2]);
        self[2] = 0;
        self[3] = 0;
        self[4] = 0;
    }
    if (b[0x25] != 0) {
        uint32_t fn = ((uint32_t *)self[0])[0x50 / 4];
        b[0x25] = 0;
        CALL_THIS(fn, self, (uint32_t)(self + 5));
    }
    b[0x26] = 0;
    return 0;
}
