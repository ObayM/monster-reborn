#include "../decomp.h"

/* releases a DC and a GDI object held by an object and clears the reference at +0x04 */
GAME_FN(0x4a4c20, THISCALL, uint32_t, Gfx_ReleaseDCAndObject, (uint8_t *self)) {
    uint32_t dc = FIELD(uint32_t, self, 0x18);
    if (dc != 0) {
        WIN32(DeleteDC, dc);
        FIELD(uint32_t, self, 0x18) = 0;
    }
    uint32_t obj = FIELD(uint32_t, self, 0x14);
    if (obj != 0) {
        WIN32(DeleteObject, obj);
        FIELD(uint32_t, self, 0x14) = 0;
    }
    FIELD(uint32_t, self, 0x04) = 0;
    return 0;
}
