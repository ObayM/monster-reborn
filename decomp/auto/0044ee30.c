#include "../decomp.h"

/* Unshares the text and marks it as not to be shared. */
GAME_FN(0x44ee30, THISCALL, void, String_Freeze, (uint32_t self)) {
    uint8_t *p = FIELD(uint8_t *, self, 4);
    if (p != NULL && p[-1] != 0 && p[-1] != 0xff) {
        uint32_t len = FIELD(uint32_t, self, 8);
        if (len > 0xfffffffdu) {
            CALL(String_ThrowLengthError);
        }
        p = FIELD(uint8_t *, self, 4);
        if (p != NULL && p[-1] != 0 && p[-1] != 0xff) {
            if (len == 0) {
                p[-1] = (uint8_t)(p[-1] - 1);
                FIELD(uint32_t, self, 4) = 0;
                FIELD(uint32_t, self, 8) = 0;
                FIELD(uint32_t, self, 0xc) = 0;
            } else {
                CALL(String_Grow, self, len);
            }
        } else if (len == 0) {
            if (p != NULL) {
                CALL(String_SetLength, self, 0);
            }
        } else if (FIELD(uint32_t, self, 0xc) < len) {
            CALL(String_Grow, self, len);
        }
    }
    p = FIELD(uint8_t *, self, 4);
    if (p != NULL) {
        p[-1] = 0xff;
    }
}
