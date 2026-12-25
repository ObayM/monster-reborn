#include "../decomp.h"

/* scalar/vector deleting destructor for a ref-counted string-like object */
GAME_FN(0x549eb0, THISCALL, uint32_t, sub_549eb0, (uint32_t self, uint32_t flags)) {
    uint32_t f = flags & 0xff;
    if (f & 2) {
        uint32_t base = self - 4;
        CALL(VectorDtorIterator_5c3c2d, self, 0x10, FIELD(uint32_t, self, -4), AT_RefStr_Release);
        if (f & 1) {
            CALL(sub_54a2d0, base);
        }
        return base;
    }
    {
        uint32_t p = FIELD(uint32_t, self, 4);
        if (p != 0) {
            uint32_t rc = p - 1;
            uint8_t c = FIELD(uint8_t, p, -1);
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, rc);
            } else {
                FIELD(uint8_t, rc, 0) = (uint8_t)(c - 1);
            }
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    if (f & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
