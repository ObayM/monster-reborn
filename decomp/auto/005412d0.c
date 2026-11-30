#include "../decomp.h"

/* initializes a string object at param_1 from the global at 0x5f6db0; on first use, builds a temp string from the current directory and passes it to 0x5414e0 */
GAME_FN(0x5412d0, CDECLCALL, uint8_t *, sub_5412d0, (uint8_t *param_1)) {
    struct {
        uint8_t b;      /* 0x00 */
        uint32_t ptr;   /* 0x04 */
        uint32_t len;   /* 0x08 */
        uint32_t cap;   /* 0x0c */
    } s;
    char buf[260];

    if (GAME_VAR(uint32_t, 0x5f6db8) == 0) {
        uint32_t n;
        CALL_STD(GAME_VAR(uint32_t, 0x5da060), 0x104, buf);
        n = 0;
        while (buf[n] != 0) n++;
        s.ptr = 0;
        s.len = 0;
        s.cap = 0;
        if ((uint8_t)CALL_THIS(0x402980, &s.ptr, n, 1) != 0) {
            uint32_t i;
            char *d = (char *)s.ptr;
            for (i = 0; i < n; i++) d[i] = buf[i];
            s.len = n;
            ((char *)s.ptr)[n] = 0;
        }
        CALL_CDECL(0x5414e0, &s);
        if (s.ptr != 0) {
            uint8_t *rc = (uint8_t *)s.ptr - 1;
            uint8_t c = *rc;
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, rc);
            } else {
                *rc = (uint8_t)(c - 1);
            }
        }
        s.ptr = 0;
        s.len = 0;
        s.cap = 0;
    }
    param_1[0] = GAME_VAR(uint8_t, 0x5f6db0);
    FIELD(uint32_t, param_1, 4) = 0;
    FIELD(uint32_t, param_1, 8) = 0;
    FIELD(uint32_t, param_1, 0xc) = 0;
    CALL_THIS(0x403f40, param_1, 0x5f6db0, 0, GAME_VAR(uint32_t, 0x5da354));
    return param_1;
}
