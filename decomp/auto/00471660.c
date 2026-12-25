#include "../decomp.h"

typedef struct LocalStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    uint8_t *ptr;       /* 0x04 */
    uint32_t size;      /* 0x08 */
    uint32_t cap;       /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, alloc) == 0 && offsetof(LocalStr, ptr) == 4 && sizeof(LocalStr) == 0x10, "LocalStr");

static void LocalStr_Release(LocalStr *s)
{
    uint8_t *p = s->ptr;
    if (p != 0) {
        uint8_t v = p[-1];
        if (v != 0 && v != 0xff) {
            p[-1] = (uint8_t)(v - 1);
        } else {
            CALL(Mem_Free, (uint32_t)(p - 1));
        }
    }
}

/* scans the 0x10-byte-stride list at self+0xdc8 for an entry whose (processed) string matches self+0x2c4 */
GAME_FN(0x471660, THISCALL, uint32_t, sub_471660, (uint32_t self))
{
    LocalStr s;
    s.alloc = ORIG_STACK(uint8_t, 0xf);

    CALL(RefString_Release, (uint32_t)&s, 0u);

    if (FIELD(uint32_t, self, 0x2c8) == 0) {
        CALL(RefString_Release, (uint32_t)&s, 1u);
        return 2;
    }

    int32_t idx = 0;
    uint32_t off = 0;
    for (;;) {
        uint32_t begin = FIELD(uint32_t, self, 0xdc8);
        int32_t count;
        if (begin == 0)
            count = 0;
        else
            count = (int32_t)(FIELD(uint32_t, self, 0xdcc) - begin) >> 4;

        if (idx >= count) {
            LocalStr_Release(&s);
            return 0;
        }

        uint32_t list = FIELD(uint32_t, self, 0xdc8);
        uint32_t elemStr = FIELD(uint32_t, list + off, 4);
        CALL(String_AssignSub, (uint32_t)&s, elemStr, 0u, GAME_VAR(uint32_t, String_NoPosition));
        CALL_THIS(AT_Str_ExtractFilename, self, (uint32_t)&s);

        uint32_t other = FIELD(uint32_t, self, 0x2c4);
        if (other == 0)
            other = String_Empty;
        uint32_t sp = (uint32_t)s.ptr;
        if (sp == 0)
            sp = String_Empty;

        if (CALL(StrICmp_5cdb20, sp, other) == 0) {
            LocalStr_Release(&s);
            return 1;
        }

        idx++;
        off += 0x10;
    }
}
