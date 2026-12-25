#include "../decomp.h"

/* sets window title / class name strings (std::string-style, refcounted) and window size 800x600, style 0xca0000 */
static void StrAssign_4120c0(uint32_t s, const char *src) {
    uint32_t len = 0;
    while (src[len]) len++;
    if (len > 0xfffffffd) {
        CALL(Xlen_5c1ad6);
    }
    uint32_t p = FIELD(uint32_t, s, 4);
    int need_copy = 1;
    int do_grow = 0;
    uint8_t c = 0;
    if (p != 0) c = FIELD(uint8_t, p, -1);
    if (p != 0 && c != 0 && c != 0xff) {
        if (len == 0) {
            FIELD(uint8_t, p, -1) = (uint8_t)(c - 1);
            CALL(RefString_Release, s, 0);
            need_copy = 0;
        } else {
            do_grow = 1;
        }
    } else {
        if (len == 0) {
            CALL(RefString_Release, s, 1);
            need_copy = 0;
        } else {
            uint32_t cap = FIELD(uint32_t, s, 0xc);
            if (cap > 0x1f || cap < len) {
                CALL(RefString_Release, s, 1);
                do_grow = 1;
            }
        }
    }
    if (!need_copy) return;
    if (do_grow) {
        CALL(String_Copy, s, len);
    }
    {
        uint8_t *d = (uint8_t *)FIELD(uint32_t, s, 4);
        uint32_t i;
        for (i = 0; i < len; i++) d[i] = (uint8_t)src[i];
        FIELD(uint32_t, s, 8) = len;
        d = (uint8_t *)FIELD(uint32_t, s, 4);
        d[len] = 0;
    }
}

GAME_FN(0x4120c0, STDCALL, uint32_t, AppInit_SetWindowStrings, (uint32_t self)) {
    StrAssign_4120c0(self, (const char *)STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"));
    StrAssign_4120c0(self + 0x10, (const char *)STR(0x5eb7a8, "YUGIOHAPPLICATION"));
    FIELD(uint32_t, self, 0x20) = 800;
    FIELD(uint32_t, self, 0x24) = 600;
    FIELD(uint32_t, self, 0x28) = 0xca0000;
    return 0;
}
