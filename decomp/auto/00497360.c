#include "../decomp.h"

/* parse/process a message buffer; returns 0 on success, 1/2/3 on the various failure stages */
static void ReleaseStr_497360(uint8_t *p) {
    if (p) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
}

/* Raw or LZSS packed pixels. */
GAME_FN(0x497360, THISCALL, uint32_t, Canvas_LoadPacked, (uint32_t this_, uint32_t a1, uint8_t *a2, uint32_t a3, uint32_t a4)) {
    uint32_t obj[0x3510];
    uint32_t *r;
    uint8_t *src;
    uint8_t *dst;
    uint32_t len, i;
    uint32_t local;

    CALL(GameFile_Construct, obj);
    if (CALL(GameFile_LoadInSearchPaths, obj, STACK_ARGS(uint32_t, 0)) != 0) {
        CALL(GameFile_Destruct, obj);
        ReleaseStr_497360(a2);
        return 1;
    }
    r = (uint32_t *)CALL(GameFile_GetData, obj);
    if (CALL(Canvas_Create, this_, r[1], r[2]) != 0) {
        CALL(GameFile_Destruct, obj);
        ReleaseStr_497360(a2);
        return 2;
    }
    if (r[3] == 0) {
        len = r[4];
        src = (uint8_t *)r + 0x18;
        dst = (uint8_t *)CALL(Canvas_GetPixels, this_);
        for (i = len >> 2; i != 0; i--) {
            *(uint32_t *)dst = *(uint32_t *)src;
            src += 4;
            dst += 4;
        }
        for (i = len & 3; i != 0; i--) {
            *dst++ = *src++;
        }
    } else {
        local = CALL(Canvas_GetPixels, this_);
        if (CALL(Lzss_Decompress, (uint8_t *)obj + 0x30, (uint8_t *)r + 0x18, &local, r[4], 0) != 0) {
            CALL(GameFile_Destruct, obj);
            ReleaseStr_497360(a2);
            return 3;
        }
    }
    CALL(GameFile_Destruct, obj);
    ReleaseStr_497360(a2);
    return 0;
}
