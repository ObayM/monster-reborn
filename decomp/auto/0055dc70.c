#include "../decomp.h"

/* releases a ref-counted string buffer (refcount byte stored just before the data) and clears the string fields */
GAME_FN(0x55dc70, THISCALL, void, RefStr_Release_55dc70, (uint8_t *self)) {
    uint8_t *data = FIELD(uint8_t *, self, 4);
    if (data != NULL) {
        uint8_t *hdr = data - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, hdr);
        } else {
            c = c - 1;
            *hdr = c;
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
