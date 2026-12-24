#include "../decomp.h"

/* initializes an ACM audio conversion stream from the object's source format */
GAME_FN(0x491090, THISCALL, uint32_t, AudioStream_Init_491090, (uint8_t *self, uint32_t param)) {
    uint8_t *base = self - 0x3c;
    uint8_t *obj = (uint8_t *)(uint32_t)CALL_CDECL(0x4924e0, param);

    if (obj != 0) {
        uint32_t vtbl = FIELD(uint32_t, obj, 0);
        uint32_t getfmt = FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl, 0x1c);
        uint8_t *fmt = (uint8_t *)(uint32_t)CALL_THIS(getfmt, obj);
        FIELD(uint32_t, base, 0x00) = (uint32_t)fmt;

        if (fmt == 0) {
            uint32_t vtbl2 = FIELD(uint32_t, obj, 0);
            uint32_t rel = FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl2, 8);
            uint32_t r = CALL_THIS(rel, obj, 1);
            return r & 0xFFFFFF00u;
        }

        if (FIELD(uint16_t, fmt, 0x00) != 1) {
            FIELD(uint32_t, base, 0x04) = 0;
            FIELD(uint32_t, base, 0x08) = 0;
            FIELD(uint32_t, base, 0x0c) = 0;
            FIELD(uint32_t, base, 0x10) = 0;
            FIELD(uint16_t, base, 0x14) = 0;
            FIELD(uint16_t, base, 0x04) = 1;

            uint32_t srcFmt = FIELD(uint32_t, base, 0x00);
            uint32_t fmtRes = CALL_STD(0x5cff0c, 0, srcFmt,
                                       (uint32_t)(base + 0x04), 0x12, 0x10000);
            if (fmtRes != 0) {
                uint32_t vtbl3 = FIELD(uint32_t, obj, 0);
                uint32_t rel3 = FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl3, 8);
                uint32_t r = CALL_THIS(rel3, obj, 1);
                return r & 0xFFFFFF00u;
            }

            uint32_t srcOpen = FIELD(uint32_t, base, 0x00);
            uint32_t openRes = CALL_STD(0x5cff06,
                                        (uint32_t)(base + 0x18), 0,
                                        srcOpen, (uint32_t)(base + 0x04),
                                        0, 0, 0, 4);
            if (openRes != 0) {
                uint32_t vtbl4 = FIELD(uint32_t, obj, 0);
                uint32_t rel4 = FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl4, 8);
                uint32_t r = CALL_THIS(rel4, obj, 1);
                return r & 0xFFFFFF00u;
            }

            uint32_t srcSize = FIELD(uint32_t, base, 0x00);
            uint16_t blockAlign = FIELD(uint16_t, (uint8_t *)(uint32_t)srcSize, 0x0c);
            uint32_t outSize = param;
            uint32_t hstream = FIELD(uint32_t, base, 0x18);
            uint32_t sizeRes = CALL_STD(0x5cff00, hstream, (uint32_t)blockAlign,
                                        (uint32_t)&outSize, 0);

            uint32_t computed = (sizeRes == 0) ? outSize : 0;
            FIELD(uint32_t, base, 0x28) = computed;
            FIELD(uint32_t, base, 0x30) = (uint32_t)obj;
            return (computed & 0xFFFFFF00u) | 1u;
        }

        uint32_t vtbl5 = FIELD(uint32_t, obj, 0);
        uint32_t rel5 = FIELD(uint32_t, (uint8_t *)(uint32_t)vtbl5, 8);
        uint32_t r = CALL_THIS(rel5, obj, 1);
        return r & 0xFFFFFF00u;
    }

    return 0;
}
