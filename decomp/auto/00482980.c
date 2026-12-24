#include "../decomp.h"

/* Registry query helper: copies a 16-byte string object, opens the key, queries a value, and releases refcounted strings */
GAME_FN(0x482980, THISCALL, uint32_t, Registry_QueryValue_482980,
        (uint32_t self, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7,
         uint32_t arg8, uint32_t arg9)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0, 0, 0, 0};
    uint32_t name;
    uint32_t hkey;
    uint32_t data;
    uint32_t ret;
    uint32_t p;
    const char *vname;
    uint8_t c;

    *(uint32_t *)(frame + 0x08) = 3;
    *(uint32_t *)(frame + 0x0c) = (uint32_t)tmp;

    CALL_THIS(0x448b00, tmp, (void *)(frame + 0x20));
    CALL_THIS(0x482440, self, tmp[0], tmp[1], tmp[2], tmp[3],
              (void *)(frame + 0x0c));

    name = *(uint32_t *)(frame + 0x34);
    vname = name ? (const char *)name : (const char *)0x5da40c;
    hkey = *(uint32_t *)(frame + 0x0c);
    data = *(uint32_t *)(frame + 0x40);

    ret = CALL_STD(GAME_VAR(uint32_t, 0x5da010),
                   hkey, vname, 0,
                   (uint32_t *)(frame + 0x08),
                   data,
                   (uint32_t *)(frame + 0x44));

    p = *(uint32_t *)(frame + 0x24);
    if (p != 0) {
        c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }

    *(uint32_t *)(frame + 0x24) = 0;
    *(uint32_t *)(frame + 0x28) = 0;
    *(uint32_t *)(frame + 0x2c) = 0;

    if (name != 0) {
        c = *(uint8_t *)(name - 1);
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, name - 1);
        } else {
            *(uint8_t *)(name - 1) = (uint8_t)(c - 1);
        }
    }

    return ret;
}
