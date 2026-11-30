#include "../decomp.h"

/* destructor-like: sets vtable, releases two refcounted string buffers (CString-style) and clears them */
GAME_FN(0x544a40, THISCALL, void, StrPair_Destroy_544a40, (uint32_t *self)) {
    uint32_t p;
    uint8_t *h;
    uint8_t c;

    self[0] = 0x5dc8b0;

    p = self[0xb];
    if (p != 0) {
        h = (uint8_t *)(p - 1);
        c = *h;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, h);
        } else {
            *h = (uint8_t)(c - 1);
        }
    }
    self[0xb] = 0;
    self[0xc] = 0;
    self[0xd] = 0;

    p = self[2];
    if (p != 0) {
        h = (uint8_t *)(p - 1);
        c = *h;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, h);
        } else {
            *h = (uint8_t)(c - 1);
        }
    }
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
}
