#include "../decomp.h"

/* release a ref-counted string buffer (count byte at ptr-1) and clear its three fields */
static void StrRelease_4a5160(uint32_t *f) {
    uint32_t p = f[0];
    if (p != 0) {
        uint8_t c = FIELD(uint8_t, (void *)p, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            FIELD(uint8_t, (void *)p, -1) = (uint8_t)(c - 1);
        }
    }
}

/* destructor: sets vtable, calls base cleanup, releases three ref-counted strings */
GAME_FN(0x4a5160, THISCALL, void, FileFinder_Destruct, (uint32_t *self)) {
    self[0] = ADDR(FileFinder_Vtable);
    CALL(FileFinder_Close, self);

    StrRelease_4a5160(&self[0x11]);
    self[0x11] = 0;
    self[0x12] = 0;
    self[0x13] = 0;

    StrRelease_4a5160(&self[6]);
    self[6] = 0;
    self[7] = 0;
    self[8] = 0;

    StrRelease_4a5160(&self[2]);
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
}
