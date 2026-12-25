#include "../decomp.h"

/* Loads this resource's data (via GameFile_Open), LZSS-decompresses into a GlobalAlloc'd buffer if needed, and decodes "YPK1" files */
GAME_FN(0x543290, THISCALL, uint32_t, Resource_Load, (uint32_t self, uint32_t param)) {
    uint32_t s[4];
    uint32_t o[6];
    uint8_t lz[0xd42c];
    uint32_t res, len, i;
    const uint8_t *src;
    uint8_t *dst;

    CALL(RefString_Release, (uint32_t)(uintptr_t)s, 0);

    src = (const uint8_t *)STR(0x5ec944, "rb");
    len = 0;
    while (src[len] != 0) len++;

    if ((uint8_t)CALL(StrBuf_Reserve, (uint32_t)(uintptr_t)s, len, 1) != 0) {
        dst = (uint8_t *)(uintptr_t)s[1];
        for (i = 0; i < len; i++) dst[i] = src[i];
        s[2] = len;
        ((uint8_t *)(uintptr_t)s[1])[len] = 0;
    }

    res = CALL(GameFile_Open, self, param, (uint32_t)(uintptr_t)s);
    CALL(RefString_Release, (uint32_t)(uintptr_t)s, 1);
    if (res != 0) return res;

    if (FIELD(uint8_t, self, 0x27) == 0) {
        uint32_t mem = WIN32(GlobalAlloc, 0x10, FIELD(uint32_t, self, 0xc) + 1);
        uint32_t esi;
        FIELD(uint32_t, self, 8) = mem;
        if (mem == 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0xc), self);
            return 3;
        }
        FIELD(uint8_t, mem, FIELD(uint32_t, self, 0xc)) = 0;
        esi = FIELD(uint32_t, self, 0x28);
        if (FIELD(uint32_t, self, 0xc) == esi) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x44), self, FIELD(uint32_t, self, 8), esi);
        } else {
            uint32_t buf, p;
            o[0] = 0x5daf40;
            o[2] = 0; o[4] = 0; o[5] = 0;
            o[1] = 0; o[3] = 0;
            buf = CALL(new_54a1d0, esi);
            o[4] = (uint32_t)(uintptr_t)&o[0];
            o[5] = (uint32_t)(uintptr_t)&o[0];
            o[1] = buf;
            o[2] = 1;
            o[3] = esi;
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x44), self, buf, FIELD(uint32_t, self, 0x28));
            CALL(Lzss_Decompress, (uint32_t)(uintptr_t)lz, o[1], self + 8, FIELD(uint32_t, self, 0xc), 0);
            p = o[4];
            o[0] = 0x5daf40;
            if (p != 0) {
                if (p == (uint32_t)(uintptr_t)&o[0]) {
                    CALL(sub_54a2d0, o[1]);
                } else {
                    FIELD(uint32_t, p, 0x14) = o[5];
                    FIELD(uint32_t, o[5], 0x10) = o[4];
                }
                o[5] = 0;
                o[4] = 0;
            }
            o[1] = 0;
            o[3] = 0;
            o[0] = STR(0x5daf3c, " >D");
        }
    }

    if (CALL(Buffer_Free_5428b0, self) != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0xc), self);
        return 5;
    }

    {
        uint32_t p = FIELD(uint32_t, self, 8);
        if (FIELD(uint32_t, p, 0) == 0x314b5059) {
            uint32_t idx = 4;
            FIELD(uint8_t, self, 0x24) = 1;
            if (FIELD(uint32_t, self, 0xc) > idx) {
                do {
                    uint8_t *q = (uint8_t *)(uintptr_t)(FIELD(uint32_t, self, 8) + idx);
                    uint8_t a = *q;
                    idx++;
                    *q = (uint8_t)((uint8_t)((a & 0xf) << 4) + (uint8_t)(a >> 4)) ^ 0xcc;
                } while (idx < FIELD(uint32_t, self, 0xc));
            }
            p = FIELD(uint32_t, self, 8) + 4;
        } else {
            FIELD(uint8_t, self, 0x24) = 0;
        }
        FIELD(uint32_t, self, 0x10) = p;
    }
    return 0;
}
