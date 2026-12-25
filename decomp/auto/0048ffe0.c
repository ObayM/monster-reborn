#include "../decomp.h"

/* Loads a resource/stream through this+0x34 helper, creates a player-like object via vtable calls, stores it at +0x30 and initialises state; returns 0 ok, 2 on load failure, 3 if no object */
GAME_FN(0x48ffe0, THISCALL, uint32_t, Music_OpenReader, (uint32_t self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *ref = (uint32_t *)(frame + 0x14);
    uint32_t *str = (uint32_t *)(frame + 0x24);
    uint32_t ref_addr = (uint32_t)(frame + 0x14);
    uint32_t str_addr = (uint32_t)(frame + 0x24);
    const char *p;
    uint32_t len, r, sub, vt, obj, ptr;

    p = (const char *)ADDR(String_Blank);
    len = 0;
    while (p[len]) len++;
    r = CALL(String_CompareSub, self + 0x34, 0, FIELD(uint32_t, self, 0x3c), 0x5f23d4, len);
    if (r == 0 || FIELD(uint32_t, self, 0x3c) == 0) {
        return 2;
    }

    sub = FIELD(uint32_t, FIELD(uint32_t, self, 0x10), 4) + self + 0x10;
    vt = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x30), sub);

    p = (const char *)FIELD(uint32_t, self, 0x38);
    if (p == 0) p = (const char *)ADDR(String_Empty);

    frame[0x24] = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, str_addr, 0);

    len = 0;
    while (p[len]) len++;
    if ((uint8_t)CALL(String_Reserve, str_addr, len, 1) != 0) {
        uint8_t *d = (uint8_t *)str[1];
        uint32_t i;
        for (i = 0; i < len; i++) d[i] = (uint8_t)p[i];
        str[2] = len;
        ((uint8_t *)str[1])[len] = 0;
    }

    sub = FIELD(uint32_t, FIELD(uint32_t, self, 0x10), 4) + self + 0x10;
    vt = FIELD(uint32_t, sub, 0);
    r = CALL_THIS(FIELD(uint32_t, vt, 0x38), sub, ref_addr);
    obj = FIELD(uint32_t, r, 4);
    vt = FIELD(uint32_t, obj, 0);
    FIELD(uint32_t, self, 0x30) = CALL_THIS(FIELD(uint32_t, vt, 4), obj, str_addr);

    ref[0] = ADDR(SharedRef_AudioFactoryVtable);
    if (ref[2] != 0) {
        if (ref[2] == ref_addr) {
            if (ref[1] != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref[1], 0), 0), ref[1], 1);
            }
        } else {
            FIELD(uint32_t, ref[2], 0xc) = ref[3];
            FIELD(uint32_t, ref[3], 8) = ref[2];
        }
        ref[3] = 0;
        ref[2] = 0;
    }
    ptr = str[1];
    ref[1] = 0;
    ref[0] = ADDR(SharedRef_BaseVtable);

    if (ptr != 0) {
        uint8_t c = FIELD(uint8_t, ptr, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ptr - 1);
        } else {
            FIELD(uint8_t, ptr, -1) = (uint8_t)(c - 1);
        }
    }

    obj = FIELD(uint32_t, self, 0x30);
    str[1] = 0;
    str[2] = 0;
    str[3] = 0;
    if (obj == 0) {
        return 3;
    }

    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x1c), obj, (uint32_t)FIELD(uint8_t, self, 0x15));
    obj = FIELD(uint32_t, self, 0x30);
    vt = FIELD(uint32_t, obj, 0);
    r = CALL_THIS(FIELD(uint32_t, vt, 0x24), obj);
    FIELD(uint32_t, self, 0x64) = r;
    if (r == 0) {
        FIELD(uint32_t, self, 0x64) = 0xfffffffe;
    }
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint8_t, self, 0x16) = 1;
    return 0;
}
