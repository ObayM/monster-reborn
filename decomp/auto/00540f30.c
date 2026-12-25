#include "../decomp.h"

/* Also frees the loaded data and deletes a temporary copy. */
GAME_FN(0x540f30, THISCALL, uint32_t, GameFile_Close, (uint32_t *self)) {
    uint32_t r;
    char *b = (char *)self;
    if (self[1] != 0) {
        r = CALL(Crt_FClose, self[1]);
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
        WIN32(GlobalFree, self[2]);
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
