#include "../decomp.h"

typedef struct StrObj16_43ba30 {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint32_t data;      /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} StrObj16_43ba30;
_Static_assert(offsetof(StrObj16_43ba30, alloc) == 0 &&
               offsetof(StrObj16_43ba30, data) == 4 &&
               offsetof(StrObj16_43ba30, len) == 8 &&
               offsetof(StrObj16_43ba30, cap) == 0xc &&
               sizeof(StrObj16_43ba30) == 16, "StrObj16_43ba30");

static void ZeroStr_43ba30(StrObj16_43ba30 *s) {
    s->alloc = 0;
    s->pad[0] = 0;
    s->pad[1] = 0;
    s->pad[2] = 0;
    s->data = 0;
    s->len = 0;
    s->cap = 0;
}

static uint32_t StrLen_43ba30(const uint8_t *p) {
    uint32_t n = 0;
    while (p[n] != 0) n++;
    return n;
}

static void RepCopy_43ba30(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

/* builds the duel/list path string, submits it through this+0x64, and initializes duel timing fields */
GAME_FN(0x43ba30, THISCALL, uint32_t, DuelList_Init,
        (uint8_t *self, const uint8_t *param1, uint32_t param2)) {
    StrObj16_43ba30 mainObj;
    StrObj16_43ba30 temp2;
    StrObj16_43ba30 temp1;
    uint32_t buf[4] = {0, 0, 0, 0};
    uint32_t prefixLen;
    uint32_t len1;
    uint32_t remaining;
    uint32_t newLen;
    uint32_t r1;
    uint32_t r2;
    uint32_t vtable;
    uint32_t fn;
    uint32_t ret;

    ZeroStr_43ba30(&mainObj);
    ZeroStr_43ba30(&temp2);
    ZeroStr_43ba30(&temp1);

    mainObj.alloc = (uint8_t)(uint32_t)param1;
    CALL(RefString_Release, &mainObj, 0);

    prefixLen = StrLen_43ba30((const uint8_t *)STR(0x5eb9f4, "duel/list/"));
    if ((CALL(StrBuf_Reserve, &mainObj, prefixLen, 1) & 0xff) != 0) {
        uint8_t *data = (uint8_t *)(uint32_t)mainObj.data;
        RepCopy_43ba30(data, (const uint8_t *)STR(0x5eb9f4, "duel/list/"), prefixLen);
        mainObj.len = prefixLen;
        data[prefixLen] = 0;
    }

    len1 = StrLen_43ba30(param1);
    remaining = GAME_VAR(uint32_t, String_NoPosition) - mainObj.len;
    if (remaining <= len1) {
        CALL(Xlen_5c1ad6);
    }

    if (len1 != 0) {
        newLen = mainObj.len + len1;
        if ((CALL(StrBuf_Reserve, &mainObj, newLen, 0) & 0xff) != 0) {
            uint8_t *data = (uint8_t *)(uint32_t)mainObj.data;
            RepCopy_43ba30(data + mainObj.len, param1, len1);
            CALL(sub_402960, &mainObj, newLen);
        }
    }

    {
        uint8_t *src = (uint8_t *)(uint32_t)mainObj.data;
        if (src == 0) {
            src = (uint8_t *)String_Empty;
        }

        r1 = CALL(String_Construct, &temp1, src, (uint8_t *)guest_frame() + 0x58);
        r2 = CALL(String_Construct, &temp2, (const uint8_t *)STR(0x5eb5e0, "Mege/y/"),
                       (uint8_t *)guest_frame() + 0x13);

        CALL(StrCopyAppend_40eed0, buf, r2, r1);

        vtable = FIELD(uint32_t, self, 0x64);
        fn = *(uint32_t *)(uint32_t)vtable;
        CALL_THIS(fn, self + 0x64, buf[0], buf[1], buf[2], buf[3]);

        CALL(RefString_Release, &temp2, 1);
        CALL(RefString_Release, &temp1, 1);
    }

    FIELD(uint32_t, self, 0xf0) = param2;
    {
        uint32_t p = FIELD(uint32_t, self, 0x6c);
        int32_t v = *(int32_t *)(p + 4);

        FIELD(uint32_t, self, 0x60) = 5;
        FIELD(uint8_t, self, 0x50) = 1;

        FIELD(int32_t, self, 0x40) = v / 10000000;
        FIELD(int32_t, self, 0x44) = (v / 100000) % 100;
        FIELD(int32_t, self, 0x48) = (v / 1000) % 100;
        FIELD(int32_t, self, 0x4c) = v % 1000;
    }

    {
        uint32_t data = mainObj.data;
        if (data == 0) {
            ret = 0;
        } else {
            uint8_t *ref = (uint8_t *)(data - 1);
            uint8_t c = *ref;
            if (c == 0 || c == 0xff) {
                ret = CALL(Mem_Free, ref);
            } else {
                *ref = (uint8_t)(c - 1);
                ret = data;
            }
        }
    }

    return ret;
}
