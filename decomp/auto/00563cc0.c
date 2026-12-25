#include "../decomp.h"

typedef struct LocalStr {
    uint8_t alloc[4]; /* 0x00 */
    uint32_t buf;     /* 0x04 */
    uint32_t len;     /* 0x08 */
    uint32_t cap;     /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, alloc) == 0 && offsetof(LocalStr, buf) == 4 &&
               offsetof(LocalStr, len) == 8 && offsetof(LocalStr, cap) == 0xc, "LocalStr");

typedef struct PairObj {
    uint8_t data[0x2c]; /* 0x00 */
    uint32_t field2c;   /* 0x2c */
    uint8_t tail[0x1c]; /* 0x30 */
} PairObj;
_Static_assert(offsetof(PairObj, field2c) == 0x2c && sizeof(PairObj) == 0x4c, "PairObj");

/* fills a RECT for the active selection and updates the dialog state */
GAME_FN(0x563cc0, THISCALL, int32_t, sub_563cc0, (uint8_t *self, void *rect)) {
    LocalStr str1 = {0};
    LocalStr str2 = {0};
    PairObj pair = {0};
    uint32_t local_80 = 0, local_7c = 0;
    uint32_t r, diff, item, obj, srcAddr, tmp, len, i;
    uint32_t bottom, right;
    uint8_t *basep, *src, *dst, *p;
    uint8_t c;
    int32_t avail;
    int add;

    FIELD(uint8_t, self, 0x4) = 0;

    r = CALL(TextParser_NextToken, self, self + 0x37c);
    if (r != 0) {
        return (int32_t)r;
    }

    diff = 0xffffffffu - FIELD(uint32_t, self, 0x37c);
    avail = (int32_t)diff;

    if (avail >= 0) {
        basep = (uint8_t *)(uint32_t)FIELD(uint32_t, self, 0x390);
        if (FIELD(int32_t, basep, 0x20) > avail) {
            item = FIELD(uint32_t, basep, 0x8) + (uint32_t)avail * 20u;
            obj = CALL(Array_GetElem, (uint8_t *)(uint32_t)item, 0);

            bottom = FIELD(uint32_t, (uint8_t *)(uint32_t)obj, 0x10) -
                     FIELD(uint32_t, (uint8_t *)(uint32_t)obj, 0x8);
            right = FIELD(uint32_t, (uint8_t *)(uint32_t)obj, 0xc) -
                    FIELD(uint32_t, (uint8_t *)(uint32_t)obj, 0x4) + 2u;

            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0, 0, right, bottom);
            FIELD(uint8_t, self, 0x4) = 1;
            return 0;
        }
        return -1;
    }

    CALL(sub_544940, &pair);
    CALL(ApplyTextAndStyle_564690, self, &pair, self + 0x7c, self + 0x37c);

    srcAddr = pair.field2c;
    if (srcAddr == 0) {
        srcAddr = 0x5da40cu;
    }
    src = (uint8_t *)(uint32_t)srcAddr;

    c = ORIG_STACK(uint8_t, 0xf);
    str1.alloc[0] = c;
    CALL(RefString_Release, &str1, 0);

    len = 0;
    while (src[len] != 0) {
        len++;
    }

    r = CALL(StrBuf_Reserve, &str1, len, 1);
    if ((r & 0xffu) != 0) {
        dst = (uint8_t *)(uint32_t)str1.buf;
        for (i = 0; i < len; i++) {
            dst[i] = src[i];
        }
        str1.len = len;
        dst[len] = 0;
    }

    if (FIELD(uint8_t, self, 0x3b0) != 0) {
        add = 1;
        if (str1.len != 0) {
            p = (uint8_t *)(uint32_t)str1.buf;
            if (p == 0) {
                p = (uint8_t *)0x5da40c;
            }
            if (*p == 0x40) {
                add = 0;
            }
        }
        if (add) {
            r = CALL(String_Prepend, &str2, 0x40, &str1);
            CALL(Str_Assign_544e00, &pair, r);

            tmp = str2.buf;
            if (tmp != 0) {
                c = *(uint8_t *)(tmp - 1u);
                if (c != 0 && c != 0xff) {
                    *(uint8_t *)(tmp - 1u) = (uint8_t)(c - 1);
                } else {
                    CALL(sub_54a2d0, tmp - 1u);
                }
            }
            str2.buf = 0;
            str2.len = 0;
            str2.cap = 0;
        }
    }

    r = CALL(Font_Measure, &pair, &local_7c, &local_80);
    if (r == 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0, 0, local_7c, local_80);
        CALL(Str_Assign_544e00, &pair, &str1);

        tmp = str1.buf;
        if (tmp != 0) {
            c = *(uint8_t *)(tmp - 1u);
            if (c != 0 && c != 0xff) {
                *(uint8_t *)(tmp - 1u) = (uint8_t)(c - 1);
            } else {
                CALL(sub_54a2d0, tmp - 1u);
            }
        }
        str1.buf = 0;
        str1.len = 0;
        str1.cap = 0;

        CALL(StrPair_Destroy, &pair);
        return 0;
    }

    tmp = str1.buf;
    if (tmp != 0) {
        c = *(uint8_t *)(tmp - 1u);
        if (c != 0 && c != 0xff) {
            *(uint8_t *)(tmp - 1u) = (uint8_t)(c - 1);
        } else {
            CALL(sub_54a2d0, tmp - 1u);
        }
    }
    str1.buf = 0;
    str1.len = 0;
    str1.cap = 0;

    CALL(StrPair_Destroy, &pair);
    return -1;
}
