#include "../decomp.h"

typedef struct LocalString {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
    uint32_t extra;     /* 0x10 */
} LocalString;
_Static_assert(offsetof(LocalString, alloc) == 0 && offsetof(LocalString, ptr) == 4 &&
               offsetof(LocalString, len) == 8 && offsetof(LocalString, cap) == 0xc &&
               offsetof(LocalString, extra) == 0x10, "LocalString");

/* initializes the output string from a global string, lazily building the current-directory path if needed */
GAME_FN(0x5412d0, CDECLCALL, uint8_t *, sub_5412d0, (uint8_t *param_1)) {
    LocalString s;
    char buf[260];

    s.extra = 0;
    if (GAME_VAR(uint32_t, 0x5f6db8) == 0) {
        uint32_t n = 0;
        uint32_t r;

        CALL_STD(GAME_VAR(uint32_t, 0x5da060), 0x104, buf);
        s.alloc = ORIG_STACK(uint8_t, 0x0b);
        while (buf[n] != 0) n++;

        s.ptr = 0;
        s.len = 0;
        s.cap = 0;

        r = CALL(StrBuf_Reserve, (uint8_t *)&s, n, 1);
        if ((uint8_t)r != 0) {
            uint32_t i;
            char *d = (char *)s.ptr;
            for (i = 0; i < n; i++) d[i] = buf[i];
            s.len = n;
            d[n] = 0;
        }

        CALL(Path_NormalizeGlobal, &s);

        if (s.ptr != 0) {
            uint8_t *rc = (uint8_t *)s.ptr - 1;
            uint8_t c = *rc;
            if (c == 0 || c == 0xff) {
                CALL(sub_54a2d0, rc);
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
    CALL(String_AssignSub, param_1, 0x5f6db0, 0, GAME_VAR(uint32_t, 0x5da354));
    return param_1;
}
