#include "../decomp.h"

/* Registry helper: opens a key from a 16-byte string-like object, then RegQueryValueExA on the (optional) value name, and releases both refcounted strings */
GAME_FN(0x482980, THISCALL, uint32_t, Registry_QueryValue_482980, (void *self, uint32_t a0, uint8_t *a1, uint32_t a2, uint32_t a3, uint32_t a4, uint8_t *name, uint32_t a6, uint32_t a7, uint32_t data, uint32_t cb)) {
    uint32_t tmp[4];
    uint32_t type = 3;
    uint32_t hkey;
    uint32_t ret;
    uint8_t c;
    const char *vname;

    CALL_THIS(0x448b00, tmp, &a0);
    CALL_THIS(0x482440, self, tmp[0], tmp[1], tmp[2], tmp[3], &hkey);
    vname = name ? (const char *)name : (const char *)0x5da40c;
    ret = CALL_STD(GAME_VAR(uint32_t, 0x5da010), hkey, vname, 0, &type, data, &cb);
    if (a1) {
        c = a1[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, a1 - 1);
        } else {
            a1[-1] = (uint8_t)(c - 1);
        }
    }
    a1 = 0;
    a2 = 0;
    a3 = 0;
    if (name) {
        c = name[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, name - 1);
        } else {
            name[-1] = (uint8_t)(c - 1);
        }
    }
    return ret;
}
