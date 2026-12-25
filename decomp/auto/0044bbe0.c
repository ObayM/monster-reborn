#include "../decomp.h"

/* builds a "Mege/y/file/..." filename string (CPU_ or FUL_ variant) into the output object */
GAME_FN(0x44bbe0, CDECLCALL, uint8_t *, MegeFileName_Build, (uint8_t *out)) {
    uint8_t *local;
    uint8_t *tmp;

    if (GAME_VAR(uint8_t, 0xa54db4) != 0) {
        int32_t idx = (int32_t)GAME_VAR(uint8_t, 0xa54db3) +
                      (int32_t)GAME_VAR(uint8_t, 0xa54db4) * 2;
        uint32_t cnt, r, edx;
        const char *p;
        const char *s;
        uint32_t len;

        local = (uint8_t *)guest_frame() + 0x20;

        if (idx < 3) {
            idx = 3;
        } else if (idx > 9) {
            idx = 9;
        }

        FIELD(uint8_t, local, 0) = (uint8_t)(uintptr_t)out;
        CALL(RefString_Release, local, 0);

        p = (const char *)STR(0x5ebc8c, "Mege/y/file/FUL_");
        for (len = 0; p[len] != 0; len++) {
        }
        CALL(String_AssignN, local, STR(0x5ebc8c, "Mege/y/file/FUL_"), len);

        cnt = ((uint32_t *)STR(0x5db080, "YGR"))[idx];
        if (cnt == 0) {
            edx = 0;
        } else {
            r = CALL(MT_Next, 0x5f25e8);
            edx = r % cnt;
        }

        s = (const char *)((uint32_t *)0x5db0a8)[(idx - 3) * 7 + (int32_t)edx];
        for (len = 0; s[len] != 0; len++) {
        }
        CALL(String_AppendN, local, s, len);

        p = (const char *)STR(0x5ebc84, ".ydc");
        for (len = 0; p[len] != 0; len++) {
        }
        CALL(String_AppendN, local, STR(0x5ebc84, ".ydc"), len);

        out[0] = FIELD(uint8_t, local, 0);
        CALL(RefString_Release, out, 0);
        CALL(String_AssignSub, out, local, 0, GAME_VAR(uint32_t, String_NoPosition));
        CALL(RefString_Release, local, 1);
        return out;
    } else {
        int32_t k = (int32_t)GAME_VAR(uint8_t, 0xa54db3);
        const char *p;
        uint32_t len, r, rem, add, room, total;
        int32_t val;
        uint32_t t;
        uint8_t *base;
        uint8_t *ptr;

        local = (uint8_t *)guest_frame() + 0x10;
        tmp = (uint8_t *)guest_frame() + 0x30;

        if (k < 1) {
            k = 1;
        } else if (k > 7) {
            k = 7;
        }

        FIELD(uint8_t, local, 0) = (uint8_t)(uintptr_t)out;
        CALL(RefString_Release, local, 0);

        p = (const char *)STR(0x5ebc70, "Mege/y/file/CPU_");
        for (len = 0; p[len] != 0; len++) {
        }
        if ((uint8_t)CALL(StrBuf_Reserve, local, len, 1)) {
            uint8_t *d = FIELD(uint8_t *, local, 4);
            uint32_t i;
            for (i = 0; i < len; i++) {
                d[i] = (uint8_t)p[i];
            }
            CALL(sub_402960, local, len);
        }

        r = CALL(MT_Next, 0x5f25e8);
        rem = r % 5u;
        val = ((int32_t *)0x5db158)[k * 5 + (int32_t)rem];
        t = CALL(sub_402fb0, tmp, (uint32_t)val,
                       (val < 0) ? 0xffffffffu : 0u, 3);
        CALL(String_AppendSub, local, t, 0, GAME_VAR(uint32_t, String_NoPosition));
        CALL(RefString_Release, tmp, 1);

        p = (const char *)STR(0x5ebc84, ".ydc");
        for (add = 0; p[add] != 0; add++) {
        }

        room = GAME_VAR(uint32_t, String_NoPosition) - FIELD(uint32_t, local, 8);
        if (!(room > add)) {
            CALL(Xlen_5c1ad6);
        }

        if (add > 0) {
            total = FIELD(uint32_t, local, 8) + add;
            if ((uint8_t)CALL(StrBuf_Reserve, local, total, 0)) {
                uint32_t oldlen = FIELD(uint32_t, local, 8);
                uint32_t i;
                base = FIELD(uint8_t *, local, 4);
                for (i = 0; i < add; i++) {
                    base[oldlen + i] = (uint8_t)p[i];
                }
                FIELD(uint32_t, local, 8) = total;
                base[total] = 0;
            }
        }

        out[0] = FIELD(uint8_t, local, 0);
        FIELD(uint32_t, out, 4) = 0;
        FIELD(uint32_t, out, 8) = 0;
        FIELD(uint32_t, out, 0xc) = 0;
        CALL(String_AssignSub, out, local, 0, GAME_VAR(uint32_t, String_NoPosition));

        ptr = FIELD(uint8_t *, local, 4);
        if (ptr != 0) {
            uint8_t c = ptr[-1];
            if (c != 0 && c != 0xff) {
                ptr[-1] = (uint8_t)(c - 1);
                return out;
            }
            CALL(Mem_Free, ptr - 1);
        }
        return out;
    }
}
