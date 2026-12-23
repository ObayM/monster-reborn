#include "../decomp.h"

/* releases a reference-counted string buffer and clears the owning fields */
GAME_FN(0x402850, THISCALL, void, RefString_Release_402850, (uint32_t *self, uint8_t release)) {
    if (release != 0) {
        uint8_t *buf = FIELD(uint8_t *, self, 4);
        if (buf != NULL) {
            uint8_t ref = buf[-1];
            if (ref == 0 || ref == 0xff) {
                CALL_CDECL(0x54a2d0, buf - 1);
            } else {
                buf[-1] = (uint8_t)(ref - 1);
            }
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
