#include "../decomp.h"

/* draws a string of digit glyphs (space = blank glyph, unknown = glyph 10) onto a surface; caches the value at +0xa8 and releases the refcounted string arg */
GAME_FN(0x46fc10, THISCALL, void, sub_46fc10, (uint32_t self, uint32_t a1, uint32_t str, int32_t flag, uint32_t a4, int32_t val)) {
    if (val == FIELD(int32_t, self, 0xa8)) {
        CALL(RefString_Release, (uint32_t)STACK_ARGS(uint32_t, 0), 1);
        return;
    }
    if (flag != 0) {
        char b[64];
        uint32_t tmp = (uint32_t)val;
        int32_t rc[4];
        uint32_t v;
        uint32_t obj = self + 0x10;
        uint32_t x = 0;
        uint32_t src;
        uint32_t n;
        char *p;

        FIELD(int32_t, self, 0xa8) = val;
        src = str;
        if (src == 0) src = ADDR(String_Empty);
        CALL(sprintf_5c43db, (uint32_t)b, src, (uint32_t)val);
        n = 0;
        if (b[0] != 0) {
            const char *q = b + 1;
            char dl;
            do {
                dl = *q;
                n++;
                q++;
            } while (dl != 0);
        }
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x68), obj,
                  FIELD(uint32_t, self, 0x90) * n, FIELD(uint32_t, self, 0x94), 0);
        if (b[0] != 0) {
            p = b;
            do {
                int32_t idx;
                uint32_t g, w, vt, o50;
                if (*p == ' ') {
                    idx = -1;
                } else {
                    *(char *)&tmp = *p;
                    idx = (int32_t)CALL(sub_5c43d0, (uint32_t)&tmp);
                }
                if (idx == -1) idx = 10;
                g = GAME_VAR(uint32_t, 0x5f3380);
                w = FIELD(uint32_t, self, 0x90);
                rc[1] = 0;
                rc[0] = (int32_t)(w * (uint32_t)idx);
                rc[2] = (int32_t)((uint32_t)(idx + 1) * w);
                rc[3] = FIELD(int32_t, self, 0x94);
                v = FIELD(uint32_t, self, 0x98);
                o50 = FIELD(uint32_t, g, 0x50);
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o50, 0), 0), o50, (uint32_t)&v);
                vt = FIELD(uint32_t, g, 0);
                CALL_THIS(FIELD(uint32_t, vt, 8), g, v, 0xffffffff);
                FIELD(uint32_t, FIELD(uint32_t, g, 0x28), v * 4) = 0;
                CALL(Surface_BlitConvert, obj, FIELD(uint32_t, FIELD(uint32_t, g, 0x60), v * 8 + 4), x, 0, (uint32_t)rc, 0, 0);
                x += FIELD(uint32_t, self, 0x90);
                p++;
            } while (*p != 0);
        }
        FIELD(uint8_t, self, 0x8a) = 1;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x64), obj, 0, 0);
    }
    if (str != 0) {
        uint8_t c = FIELD(uint8_t, str, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, str - 1);
        } else {
            FIELD(uint8_t, str, -1) = (uint8_t)(c - 1);
        }
    }
}
