#include "../decomp.h"

typedef struct Str {
    uint8_t alloc;   /* 0x00 */
    uint8_t *ptr;    /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t res;    /* 0x0c */
} Str;
_Static_assert(offsetof(Str, ptr) == 4 && offsetof(Str, len) == 8 && offsetof(Str, res) == 0xc, "Str");

static uint32_t CStrLen_5422c0(uint32_t addr) {
    uint32_t n = 0;
    while (GAME_VAR(uint8_t, addr + n) != 0) n++;
    return n;
}

/* erase up to n leading chars of the string */
static void EraseFront_5422c0(Str *a, uint32_t n) {
    uint32_t len;
    uint8_t *p;
    uint32_t rem;
    CALL(Str_Unshare, a);
    len = a->len;
    if (len < n) {
        n = len;
        if (n == 0) return;
    }
    p = a->ptr;
    rem = len - n;
    CALL(memmove_5c38c0, p, p + n, rem);
    rem = a->len - n;
    if ((uint8_t)CALL(StrBuf_Reserve, a, rem, 0) != 0) {
        CALL(sub_402960, a, rem);
    }
}

/* normalizes a path string: resolves drive/current dir prefix, strips leading ../ ./ etc, converts '/' to '\\' */
GAME_FN(0x5422c0, CDECLCALL, Str *, Path_Normalize, (Str *out, Str *p2)) {
    uint8_t c91;
    Str A, T1, T2, T3, *part;
    int32_t r;
    uint32_t pos;
    uint32_t bl;
    uint8_t *esi;
    uint8_t *end;
    uint32_t skip;

    /* the allocator byte is never written */
    A.alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(RefString_Release, &A, 0);
    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, p2, &T1, 0, 2), STR(0x5eca48, "\\\\"));
    CALL(RefString_Release, &T1, 1);
    if (r == 0) {
        CALL(String_AssignSub, &A, p2, 0, GAME_VAR(uint32_t, String_NoPosition));
    } else {
        c91 = 0x3a;
        pos = CALL(String_Find, p2, (uint32_t)&c91, 0, 1);
        if (pos != GAME_VAR(uint32_t, String_NoPosition)) {
            CALL(String_AssignSub, &A, p2, 0, GAME_VAR(uint32_t, String_NoPosition));
        } else {
            uint32_t rp;
            T1.alloc = c91;
            CALL(RefString_Release, &T1, 0);
            rp = CALL(sub_5412d0, &T2);
            CALL(String_AssignSub, &T1, rp, 0, GAME_VAR(uint32_t, String_NoPosition));
            CALL(RefString_Release, &T2, 1);
            CALL(String_AssignSub, &A, p2, 0, GAME_VAR(uint32_t, String_NoPosition));

            for (;;) {
                part = (Str *)CALL(String_Substr, &A, &T3, 0, 3);
                r = (int32_t)CALL(String_CompareSub, part, 0, part->len, STR(0x5eca5c, "..\\"), CStrLen_5422c0(STR(0x5eca5c, "..\\")));
                if (r == 0) {
                    bl = 1;
                } else {
                    part = (Str *)CALL(String_Substr, &A, &T2, 0, 3);
                    r = (int32_t)CALL(String_CompareSub, part, 0, part->len, STR(0x5eca58, "../"), CStrLen_5422c0(STR(0x5eca58, "../")));
                    bl = (r == 0);
                    CALL(RefString_Release, &T2, 1);
                }
                CALL(RefString_Release, &T3, 1);
                if (bl) {
                    CALL(Path_StripFileName, &T1);
                    EraseFront_5422c0(&A, 3);
                    continue;
                }

                r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T3, 0, 2), STR(0x5eca54, ".\\"));
                if (r == 0) {
                    bl = 1;
                } else {
                    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T2, 0, 2), STR(0x5eca50, "./"));
                    bl = (r == 0);
                    CALL(RefString_Release, &T2, 1);
                }
                CALL(RefString_Release, &T3, 1);
                if (bl) {
                    EraseFront_5422c0(&A, 2);
                    continue;
                }

                if (A.len == 0) {
                    CALL(Xran_5c1d02);
                }
                CALL(sub_44ee30, &A);
                if ((GAME_VAR(uint8_t, 0xa59841 + (uint32_t)A.ptr[0]) & 4) == 0) {
                    r = (int32_t)CALL(String_CompareCStr, CALL(String_Substr, &A, &T3, 0, 1), 0x5ec648);
                    if (r == 0) {
                        bl = 1;
                    } else {
                        part = (Str *)CALL(String_Substr, &A, &T2, 0, 1);
                        r = (int32_t)CALL(String_CompareSub, part, 0, part->len, 0x5eb634, CStrLen_5422c0(0x5eb634));
                        bl = (r == 0);
                        CALL(RefString_Release, &T2, 1);
                    }
                    CALL(RefString_Release, &T3, 1);
                    if (bl) {
                        EraseFront_5422c0(&A, 1);
                        continue;
                    }
                }
                break;
            }

            {
                uint32_t t = CALL(StrCopyAppend_40eed0, &T3, &T1, &A);
                CALL(String_AssignSub, &A, t, 0, GAME_VAR(uint32_t, String_NoPosition));
                CALL(RefString_Release, &T3, 1);
                CALL(RefString_Release, &T1, 1);
            }
        }
    }

    skip = 0;
    CALL(sub_44ee30, &A);
    esi = A.ptr;
    for (;;) {
        CALL(sub_44ee30, &A);
        end = A.ptr;
        if (end != 0) end = end + A.len;
        if (esi == end) break;
        if (skip) {
            skip = 0;
            esi++;
        } else {
            if (*esi == 0x2f) *esi = 0x5c;
            if ((GAME_VAR(uint8_t, 0xa59841 + (uint32_t)*esi) & 4) != 0) skip = 1;
            esi++;
        }
    }

    out->alloc = A.alloc;
    CALL(RefString_Release, out, 0);
    CALL(String_AssignSub, out, &A, 0, GAME_VAR(uint32_t, String_NoPosition));
    if (A.ptr != 0) {
        uint8_t b = A.ptr[-1];
        if (b == 0 || b == 0xff) {
            CALL(Mem_Free, A.ptr - 1);
        } else {
            A.ptr[-1] = (uint8_t)(b - 1);
        }
    }
    return out;
}
