#include "../decomp.h"

/* copy-on-write string: detach from a shared buffer by making a private copy of the contents */
GAME_FN(0x404230, THISCALL, void, Str_Unshare_404230, (uint32_t self)) {
    char *src = FIELD(char *, self, 4);
    uint32_t len;
    char *p;
    char *dst;
    uint32_t i;
    uint8_t rc;

    if (src == 0) return;
    rc = (uint8_t)src[-1];
    if (rc == 0) return;
    if (rc == 0xff) return;
    src[-1] = (char)(rc - 1);
    FIELD(uint32_t, self, 4) = 0;
    FIELD(uint32_t, self, 8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;

    len = 0;
    p = src;
    while (*p++ != 0) len++;

    if (len > 0xfffffffdu) {
        CALL_CDECL(0x5c1ad6);
    }

    p = FIELD(char *, self, 4);
    if (p == 0 || (uint8_t)p[-1] == 0 || (uint8_t)p[-1] == 0xff) {
        if (len == 0) {
            CALL_THIS(0x402850, self, 1);
            return;
        }
        {
            uint32_t cap = FIELD(uint32_t, self, 0xc);
            if (!(cap <= 0x1f && cap >= len)) {
                CALL_THIS(0x402850, self, 1);
                CALL_THIS(0x402aa0, self, len);
            }
        }
    } else {
        if (len == 0) {
            p[-1] = (char)((uint8_t)p[-1] - 1);
            CALL_THIS(0x402850, self, 0);
            return;
        }
        CALL_THIS(0x402aa0, self, len);
    }

    dst = FIELD(char *, self, 4);
    for (i = 0; i < len; i++) dst[i] = src[i];
    FIELD(uint32_t, self, 8) = len;
    FIELD(char *, self, 4)[len] = 0;
}
