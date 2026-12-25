#include "../decomp.h"

typedef struct { volatile uint32_t pad; volatile uint32_t ptr; volatile uint32_t len; volatile uint32_t cap; } GStr_5428d0;
#define F32_(b, o) (*(volatile uint32_t *)((uint32_t)(b) + (o)))
#define F8_(b, o) (*(volatile uint8_t *)((uint32_t)(b) + (o)))

static int cmpz_5428d0(uint32_t a, uint32_t b) {
    for (;;) {
        uint8_t x = *(volatile uint8_t *)a, y = *(volatile uint8_t *)b;
        if (x != y) return x < y ? -1 : 1;
        if (x == 0) return 0;
        a++; b++;
    }
}

static uint32_t strlen_5428d0(uint32_t a) {
    uint32_t n = 0;
    while (*(volatile uint8_t *)(a + n)) n++;
    return n;
}

static void relref_5428d0(uint32_t p) {
    if (p) {
        uint8_t c = *(volatile uint8_t *)(p - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            *(volatile uint8_t *)(p - 1) = (uint8_t)(c - 1);
        }
    }
}

/* opens a game data file (plain file, or entry inside an archive .dat), sets size/offset fields */
GAME_FN(0x5428d0, THISCALL, uint32_t, GameFile_Open, (uint32_t self, uint32_t name, uint32_t mode)) {
    GStr_5428d0 A, B, C, D, T, Tmp;
    volatile uint8_t fbuf[12];
    volatile uint32_t cnt;
    volatile uint32_t AP[3];
    volatile uint32_t SR[4];

    uint8_t ubv;
    uint32_t md, p, q, s, r, fp, obj, arr, rec, sp, n, wp, esi, npos;
    int32_t lo, hi, mid, c, i;

    if (F32_(name, 8) == 0) return 0xffffffff;
    md = 0;
    cnt = 0;
    npos = String_NoPosition;
    CALL(String_AssignSub, self + 0x14, name, 0, npos);
    CALL_THIS(F32_(F32_(self, 0), 0xc), self);
    p = F32_(name, 4);
    q = p ? p : ADDR(String_Empty);
    if (*(volatile char *)q == '!') {
        s = p ? p : ADDR(String_Empty);
        if ((int32_t)CALL(sub_5c5afe, s, STR(0x5eca64, "!%x,%x"), self + 8, self + 0xc) != 2) return 6;
        F32_(self, 0x28) = F32_(self, 0xc);
        F32_(self, 0x10) = F32_(self, 8);
        F8_(self, 0x27) = 1;
        return 0;
    }
    ubv = ORIG_STACK(uint8_t, 0x17);   /* the original copies this never-written byte (an empty std::allocator) */
    F8_(self, 0x27) = 0;
    *(volatile uint8_t *)&C.pad = ubv;
    CALL(RefString_Release, (uint32_t)&C, 0);
    r = CALL(Path_Normalize, (uint32_t)&T, name);
    q = F32_(r, 4);
    if (q == 0) q = ADDR(String_Empty);
    n = strlen_5428d0(q);
    CALL(String_AssignN, (uint32_t)&C, q, n);
    CALL(RefString_Release, (uint32_t)&T, 1);
    p = F32_(mode, 4);
    if (p == 0) p = ADDR(String_Empty);
    q = F32_(name, 4);
    if (q == 0) q = ADDR(String_Empty);
    fp = CALL(sub_5c5aeb, q, p);
    F32_(self, 4) = fp;
    if (fp != 0) {
        CALL(sub_5c5767, fp, 0, 2);
        r = CALL(sub_5c5820, F32_(self, 4));
        F32_(self, 0xc) = r;
        CALL(sub_5c5767, F32_(self, 4), 0, 0);
        if (F32_(self, 0xc) == 0xffffffff) {
            F32_(self, 0xc) = 0;
            CALL(Buffer_Free_5428b0, self);
            relref_5428d0(C.ptr);
            return 2;
        }
        F32_(self, 0x28) = F32_(self, 0xc);
        F32_(self, 0x2c) = 0;
        relref_5428d0(C.ptr);
        return 0;
    }

    *(volatile uint8_t *)&B.pad = *(volatile uint8_t *)&C.pad;
    CALL(RefString_Release, (uint32_t)&B, 0);
    CALL(String_AssignSub, (uint32_t)&B, (uint32_t)&C, 0, npos);
    *(volatile uint8_t *)&A.pad = *(volatile uint8_t *)&C.pad;
    CALL(RefString_Release, (uint32_t)&A, 0);
    CALL(String_AssignSub, (uint32_t)&A, (uint32_t)&C, 0, npos);

L:
    CALL(Path_StripFileName, (uint32_t)&A);
    *(volatile uint8_t *)&D.pad = *(volatile uint8_t *)&A.pad;
    CALL(RefString_Release, (uint32_t)&D, 0);
    CALL(String_AssignSub, (uint32_t)&D, (uint32_t)&A, 0, npos);
    CALL(Path_StripFileName, (uint32_t)&D);
    p = A.ptr;
    if (p == 0) p = ADDR(String_Empty);
    r = CALL(String_CompareSub, (uint32_t)&D, 0, D.len, p, A.len);
    if (r == 0) {
        CALL(RefString_Release, (uint32_t)&D, 1);
        CALL(RefString_Release, (uint32_t)&A, 1);
        CALL(RefString_Release, (uint32_t)&B, 1);
        CALL(RefString_Release, (uint32_t)&C, 1);
        return 1;
    }
    CALL(RefString_Release, (uint32_t)&D, 1);
    r = CALL(String_Substr, (uint32_t)&C, (uint32_t)&Tmp, A.len, C.len - A.len);
    CALL(String_AssignSub, (uint32_t)&B, r, 0, npos);
    CALL(RefString_Release, (uint32_t)&Tmp, 1);
    esi = A.len - 1;
    if (A.len < esi || A.ptr == 0) {
        wp = ADDR(String_Empty);
    } else {
        CALL(sub_44ee30, (uint32_t)&A);
        wp = A.ptr + esi;
    }
    *(volatile uint8_t *)wp = 0x2e;
    n = strlen_5428d0(STR(0x5eca60, "dat"));
    CALL(String_AppendN, (uint32_t)&A, STR(0x5eca60, "dat"), n);
    p = F32_(mode, 4);
    if (p == 0) p = ADDR(String_Empty);
    q = A.ptr;
    if (q == 0) q = ADDR(String_Empty);
    fp = CALL(sub_5c5aeb, q, p);
    F32_(self, 4) = fp;
    if (fp == 0) goto L;

    CALL(String_MakeLower, (uint32_t)&A);
    esi = GAME_VAR(uint32_t, 0x5f6d9c);
    if (esi != GAME_VAR(uint32_t, 0x5f6da0)) {
        do {
            uint32_t o = F32_(esi, 4);
            p = A.ptr;
            if (p == 0) p = ADDR(String_Empty);
            r = CALL(String_CompareSub, o, 0, F32_(o, 8), p, A.len);
            if (r == 0) {
                obj = F32_(esi, 4);
                md = 3;
                cnt = F32_(obj, 0x10);
                goto search;
            }
            esi += 0x10;
        } while (esi != GAME_VAR(uint32_t, 0x5f6da0));
    }
    fbuf[8] = 0;
    r = CALL(sub_5c59a3, (uint32_t)fbuf, 8, 1, F32_(self, 4));
    if (r == 0) {
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
    if (cmpz_5428d0((uint32_t)fbuf, STR(0x5ec9e8, "KCEJYUGI")) == 0) {
        md = 3;
    } else if (md == 0) {
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
    r = CALL(sub_5c59a3, (uint32_t)&cnt, 4, 1, F32_(self, 4));
    if (r == 0) {
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
    obj = CALL(Mem_Alloc, 0x20);
    if (obj != 0) {
        F8_(obj, 0) = ubv;
        CALL(RefString_Release, obj, 0);
        F32_(obj, 0x14) = STR(0x5dc8a8, "@@T");
        F32_(obj, 0x18) = 0;
        F8_(obj, 0x1c) = 0;
    } else {
        obj = 0;
    }
    CALL(String_AssignSub, obj, (uint32_t)&A, 0, npos);
    F32_(obj, 0x10) = cnt;
    r = CALL(Mem_Alloc, cnt * 0x10c);
    AP[0] = STR(0x5dc8a8, "@@T");
    AP[1] = r;
    *(volatile uint8_t *)&AP[2] = 1;
    CALL(OwnPtr_MoveAssign, obj + 0x14, (uint32_t)AP);
    AP[0] = STR(0x5dc8a8, "@@T");
    CALL(Resource_Release, (uint32_t)AP);
    r = CALL(sub_5c59a3, F32_(obj, 0x18), cnt * 0x10c, 1, F32_(self, 4));
    if (r == 0) {
        if (obj != 0) {
            F32_(obj, 0x14) = STR(0x5dc8a8, "@@T");
            CALL(Resource_Release, obj + 0x14);
            CALL(RefString_Release, obj, 1);
            CALL(Mem_Free, obj);
        }
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
    i = 0;
    if (0 < (int32_t)cnt) {
        uint32_t off = 0;
        do {
            CALL(Str_SwapNibbles, off + F32_(obj, 0x18));
            i++;
            off += 0x10c;
        } while (i < (int32_t)cnt);
    }
    SR[1] = 0;
    SR[0] = 0x5dc8a0;
    SR[3] = 0;
    SR[2] = 0;
    CALL(SharedRef_Set, (uint32_t)SR, obj);
    CALL(Vec16_Insert_544190, 0x5f6d98, GAME_VAR(uint32_t, 0x5f6da0), (uint32_t)SR);
    CALL(sub_543df0, (uint32_t)SR);

search:
    CALL(String_MakeLower, (uint32_t)&B);
    lo = 0;
    hi = (int32_t)cnt - 1;
    if (hi > 0) {
        arr = F32_(obj, 0x18);
        do {
            mid = (hi + lo) / 2;
            sp = B.ptr;
            if (sp == 0) sp = ADDR(String_Empty);
            c = cmpz_5428d0(arr + (uint32_t)mid * 0x10c, sp);
            if (c < 0) {
                lo = mid + 1;
            } else if (c == 0) {
                rec = arr + (uint32_t)mid * 0x10c;
                goto hit;
            } else {
                hi = mid;
            }
        } while (lo < hi);
    }
    sp = B.ptr;
    if (sp == 0) sp = ADDR(String_Empty);
    rec = F32_(obj, 0x18) + (uint32_t)lo * 0x10c;
    if (cmpz_5428d0(rec, sp) != 0) {
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
hit:
    F32_(self, 0xc) = F32_(rec, 0x104);
    F32_(self, 0x28) = F32_(rec, 0x108);
    F32_(self, 0x2c) = F32_(rec, 0x100);
    F8_(self, 0x26) = 1;
    r = CALL(sub_5c5767, F32_(self, 4), F32_(self, 0x2c), 0);
    if (r != 0) {
        CALL(Buffer_Free_5428b0, self);
        goto L;
    }
    relref_5428d0(A.ptr);
    A.ptr = 0;
    A.len = 0;
    A.cap = 0;
    relref_5428d0(B.ptr);
    B.ptr = 0;
    B.len = 0;
    B.cap = 0;
    relref_5428d0(C.ptr);
    return 0;
}
