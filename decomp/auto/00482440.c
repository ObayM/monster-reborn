#include "../decomp.h"

typedef struct DStr {
    uint32_t a;     /* 0x00 allocator byte */
    uint32_t ptr;   /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} DStr;

static void DStr_Release_482440(uint32_t p) {
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}

/* takes a by-value string, builds a substring copy, passes it through three member calls */
GAME_FN(0x482440, THISCALL, uint32_t, Registry_OpenKey, (uint32_t self, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, int32_t *out)) {
    DStr arg, s, s2, s3;
    uint32_t r, r2;

    arg.a = p1; arg.ptr = p2; arg.len = p3; arg.cap = p4;

    s.a = p1 & 0xff;
    s.ptr = 0; s.len = 0; s.cap = 0;
    CALL(String_AssignSub, &s, (uint32_t)&arg, 0, String_NoPosition);
    r = CALL(Registry_FindKey, self, s.a, s.ptr, s.len, s.cap);
    *out = (int32_t)r;
    if (r == 0) {
        CALL(String_CopyConstruct, &s2, (uint32_t)&arg);
        r2 = CALL(Registry_CreateKey, self, s2.a, s2.ptr, s2.len, s2.cap, (uint32_t)out);
        if (r2 != 0) {
            DStr_Release_482440(arg.ptr);
            return r2;
        }
        {
            uint32_t v = (uint32_t)*out;
            CALL(String_CopyConstruct, &s3, (uint32_t)&arg);
            CALL(Registry_AddKey, self, s3.a, s3.ptr, s3.len, s3.cap, v);
        }
    }
    DStr_Release_482440(arg.ptr);
    return 0;
}
