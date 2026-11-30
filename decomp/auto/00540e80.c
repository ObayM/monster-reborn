#include "../decomp.h"

/* destructor: resets vtable, calls base cleanup, releases refcounted string buffer at +0x18 */
GAME_FN(0x540e80, THISCALL, void, sub_540e80_540e80, (uint32_t *self)) {
    char *p;
    char c;
    self[0] = 0x5dc7d0;
    CALL_THIS(0x540f30, self);
    if (self[6] != 0) {
        p = (char *)(self[6] - 1);
        c = *p;
        if (c == 0 || c == (char)-1) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (char)(c - 1);
        }
    }
    self[6] = 0;
    self[7] = 0;
    self[8] = 0;
    self[0] = 0x5dc838;
}
