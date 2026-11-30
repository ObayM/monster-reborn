#include "../decomp.h"

/* clears a container: closes registry keys in the element array, destroys elements, frees the array, releases the refcounted string */
GAME_FN(0x481ef0, THISCALL, void, RegKeyList_Clear_481ef0, (uint8_t *self)) {
    uint8_t *edi, *ebx, *ebp;
    edi = FIELD(uint8_t *, self, 0x14);
    if (edi != FIELD(uint8_t *, self, 0x18)) {
        do {
            uint32_t *p = FIELD(uint32_t *, edi, 4);
            CALL_STD(GAME_VAR(uint32_t, 0x5da004), p[0]);
            edi += 0x10;
        } while (edi != FIELD(uint8_t *, self, 0x18));
    }
    ebx = FIELD(uint8_t *, self, 0x18);
    ebp = FIELD(uint8_t *, self, 0x14);
    edi = ebp;
    while (edi != ebx) {
        uint32_t *vt = FIELD(uint32_t *, edi, 0);
        CALL_THIS(vt[0], edi, 0);
        edi += 0x10;
    }
    FIELD(uint8_t *, self, 0x18) = ebp;
    edi = FIELD(uint8_t *, self, 0x14);
    while (edi != ebp) {
        uint32_t *vt = FIELD(uint32_t *, edi, 0);
        CALL_THIS(vt[0], edi, 0);
        edi += 0x10;
    }
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0x14));
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    {
        uint8_t *s = FIELD(uint8_t *, self, 4);
        if (s != 0) {
            uint8_t c = s[-1];
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, (uint32_t)(s - 1));
            } else {
                s[-1] = (uint8_t)(c - 1);
            }
        }
    }
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
}
