#include "../decomp.h"

/* releases a reference on a refcounted string buffer (refcount byte stored just before data) and clears the string fields */
GAME_FN(0x402850, THISCALL, void, RefString_Release_402850, (uint32_t self, uint32_t doRelease)) {
    if ((uint8_t)doRelease != 0) {
        uint32_t data = FIELD(uint32_t, self, 4);
        if (data != 0) {
            uint32_t p = data - 1;
            uint8_t c = FIELD(uint8_t, p, 0);
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, p);
            } else {
                c = (uint8_t)(c - 1);
                FIELD(uint8_t, p, 0) = c;
            }
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
