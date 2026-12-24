#include "../decomp.h"

/* destructor: tears down a vector of 8-byte {flag, owned object} entries, then the base part */
GAME_FN(0x55ff60, THISCALL, uint32_t, sub_55ff60, (uint32_t *self)) {
    char *end;
    char *p;
    self[0] = 0x5dcd68;
    CALL_THIS(0x560100, self);
    end = (char *)self[0x19];
    p = (char *)self[0x18];
    for (; p != end; p += 8) {
        if (*p != 0) {
            uint32_t *obj = *(uint32_t **)(p + 4);
            if (obj != 0) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        }
    }
    CALL_CDECL(0x54a2d0, self[0x18]);
    self[0x18] = 0;
    self[0x19] = 0;
    self[0x1a] = 0;
    return CALL_THIS(0x549630, self);
}
