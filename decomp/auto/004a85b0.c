#include "../decomp.h"

/* Sets up two small pool/list members (16-byte and 4-byte element buffers, count+1 entries) and stores the count at +0x38 */
static void sub_4a85b0_init_4a85b0(uint8_t *s, uint32_t bytes, uint32_t count, uint32_t elemsz) {
    uint32_t p;
    uint32_t cur;
    FIELD(uint32_t, s, 0x14) = 0;
    FIELD(uint32_t, s, 0x10) = 0;
    p = CALL_CDECL(0x54a1d0, bytes);
    cur = FIELD(uint32_t, s, 0x10);
    if (cur != 0) {
        if (cur == (uint32_t)s) {
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, s, 4));
        } else {
            FIELD(uint32_t, cur, 0x14) = FIELD(uint32_t, s, 0x14);
            FIELD(uint32_t, FIELD(uint32_t, s, 0x14), 0x10) = FIELD(uint32_t, s, 0x10);
        }
        FIELD(uint32_t, s, 0x14) = 0;
        FIELD(uint32_t, s, 0x10) = 0;
    }
    FIELD(uint32_t, s, 4) = 0;
    FIELD(uint32_t, s, 0xc) = 0;
    if (p != 0) {
        FIELD(uint32_t, s, 4) = p;
        FIELD(uint32_t, s, 8) = elemsz;
        FIELD(uint32_t, s, 0x14) = (uint32_t)s;
        FIELD(uint32_t, s, 0x10) = (uint32_t)s;
        FIELD(uint32_t, s, 0xc) = count;
    }
}

GAME_FN(0x4a85b0, THISCALL, void, sub_4a85b0, (uint8_t *self, uint32_t n)) {
    uint32_t cnt = n + 1;
    sub_4a85b0_init_4a85b0(self + 4, cnt << 4, cnt, 0x10);
    sub_4a85b0_init_4a85b0(self + 0x1c, cnt * 4, cnt, 4);
    FIELD(uint32_t, self, 0x38) = n;
}
