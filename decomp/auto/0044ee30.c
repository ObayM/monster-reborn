#include "../decomp.h"

/* refcounted string: shrink/unshare buffer to current length, then mark buffer as locked (refcount byte 0xff) */
GAME_FN(0x44ee30, THISCALL, void, sub_44ee30, (uint32_t self)) {
    uint8_t *p = FIELD(uint8_t *, self, 4);
    if (p != NULL && p[-1] != 0 && p[-1] != 0xff) {
        uint32_t len = FIELD(uint32_t, self, 8);
        if (len > 0xfffffffdu) {
            CALL_CDECL(0x5c1ad6);
        }
        p = FIELD(uint8_t *, self, 4);
        if (p != NULL && p[-1] != 0 && p[-1] != 0xff) {
            if (len == 0) {
                p[-1] = (uint8_t)(p[-1] - 1);
                FIELD(uint32_t, self, 4) = 0;
                FIELD(uint32_t, self, 8) = 0;
                FIELD(uint32_t, self, 0xc) = 0;
            } else {
                CALL_THIS(0x402aa0, self, len);
            }
        } else if (len == 0) {
            if (p != NULL) {
                CALL_THIS(0x402960, self, 0);
            }
        } else if (FIELD(uint32_t, self, 0xc) < len) {
            CALL_THIS(0x402aa0, self, len);
        }
    }
    p = FIELD(uint8_t *, self, 4);
    if (p != NULL) {
        p[-1] = 0xff;
    }
}
