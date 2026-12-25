#include "../decomp.h"

#define RD(a, off) (*(uint32_t *)((uint32_t)(a) + (off)))
#define VT(o, off) RD(RD((o), 0), (off))
#define B8(a, off) (*(uint8_t *)((uint32_t)(a) + (off)))

static void StrRelPtr_55e340(uint32_t p) {
    uint8_t c = B8(p, -1);
    if (c == 0 || c == 0xff) {
        CALL(Mem_Free, p - 1);
    } else {
        B8(p, -1) = (uint8_t)(c - 1);
    }
}

/* low 32 bits of (n * 1000) / d using 64-bit intermediate, d unsigned */
static uint32_t MulDiv1000_55e340(uint32_t n, uint32_t d) {
    uint32_t a = n & 0xffff, b = n >> 16;
    uint32_t p0 = a * 1000, p1 = b * 1000;
    uint32_t lo = n * 1000;
    uint32_t hi = (p1 + (p0 >> 16)) >> 16;
    uint32_t r = 0, q = 0;
    int i;
    for (i = 63; i >= 0; i--) {
        uint32_t bit = (i >= 32) ? ((hi >> (i - 32)) & 1) : ((lo >> i) & 1);
        uint32_t carry = r >> 31;
        r = (r << 1) | bit;
        if (carry || r >= d) {
            r -= d;
            if (i < 32) q |= (1u << i);
        }
    }
    return q;
}

/* CSound::Load - creates a DirectSound buffer for the sound and fills it */
GAME_FN(0x55e340, THISCALL, uint32_t, CSound_Load, (uint32_t self, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5)) {
    uint32_t sbase = self + 8;
    uint32_t pstr = (uint32_t)STACK_ARGS(uint32_t, 0);
    volatile uint32_t local_54 = 0;
    volatile uint32_t node;
    volatile uint32_t ptr1 = 0;
    uint32_t locStr[4];
    uint32_t blk[4];
    uint32_t desc[5];
    uint32_t fmt[5];
    uint32_t locp = (uint32_t)locStr;
    uint32_t n, len, e, p, r, i, obj, buf, ds, snd, q, vol;

    if (RD(GAME_VAR(uint32_t, 0x5f6d64), 4) == 0) goto fail;

    CALL_THIS(VT(self, 0x48), self);
    n = GAME_VAR(uint32_t, String_NoPosition);
    CALL(Str_Unshare, sbase);
    len = RD(sbase, 8);
    if (len < n) n = len;
    if (n != 0) {
        p = RD(sbase, 4);
        CALL(memmove_5c38c0, p, p + n, len - n);
        e = RD(sbase, 8) - n;
        if ((uint8_t)CALL(StrBuf_Reserve, sbase, e, 0)) {
            RD(sbase, 8) = e;
            B8(RD(sbase, 4), e) = 0;
        }
    }
    if (p4 == 0) goto okrel;

    node = RD(GAME_VAR(uint32_t, 0xa536fc), 0);
    while (node != GAME_VAR(uint32_t, 0xa536fc)) {
        obj = RD(node, 0xc);
        if (obj != self) {
            p = p3 ? p3 : String_Empty;
            r = CALL(String_CompareSub, obj + 8, 0, RD(obj + 8, 8), p, p4);
            if (r == 0) {
                CALL_THIS(VT(RD(node, 0xc), 0x4c), RD(node, 0xc));
                ds = RD(GAME_VAR(uint32_t, 0x5f6d64), 4);
                r = CALL_STD(VT(ds, 0x14), ds, RD(RD(node, 0xc), 4), self + 4);
                if (r != 0) goto fail;
                CALL(String_AssignSub, sbase, pstr, 0, GAME_VAR(uint32_t, String_NoPosition));
                RD(self, 0x20) = RD(RD(node, 0xc), 0x20);
                goto okrel;
            }
        }
        CALL(MapIter_Increment_55fb20, (uint32_t)&node);
    }

    if (RD(self, 0x2c) == 0) {
        uint32_t s = self + 0x28;
        CALL_THIS(RD(RD(self, 0x28), 4), s);
        p = CALL(Mem_Alloc, 4);
        if (p) {
            RD(p, 0) = 0x5dbe48;
        }
        RD(s, 4) = p;
        RD(s, 0xc) = s;
        RD(s, 8) = s;
    }

    p = p3 ? p3 : String_Empty;
    B8(locp, 0) = (uint8_t)p2;
    CALL(RefString_Release, locp, 0);
    len = 0;
    while (B8(p, len) != 0) len++;
    if ((uint8_t)CALL(StrBuf_Reserve, locp, len, 1)) {
        uint32_t dst = RD(locp, 4);
        for (i = 0; i < len; i++) B8(dst, i) = B8(p, i);
        CALL(sub_402960, locp, len);
    }
    obj = RD(self, 0x2c);
    snd = CALL_THIS(VT(obj, 4), obj, locp);
    CALL(RefString_Release, locp, 1);
    if (snd == 0) {
        r = CALL(String_ConcatCStr_492990, locp, 0x5ecea4, pstr);
        blk[0] = 0; blk[1] = 0; blk[2] = 0; blk[3] = 0;
        CALL(String_ConcatCStr_404300, (uint32_t)blk, r, 0x5ec910);
        CALL_THIS(AT_String_ReleaseRef, 0x5f6d6c, blk[0], blk[1], blk[2], blk[3]);
        CALL(RefString_Release, locp, 1);
        goto fail;
    }

    local_54 = CALL_THIS(VT(snd, 0x24), snd);
    desc[0] = 0x14;
    desc[1] = 0xa0;
    desc[2] = local_54;
    desc[3] = 0;
    desc[4] = CALL_THIS(VT(snd, 0x20), snd);

    ds = RD(GAME_VAR(uint32_t, 0x5f6d64), 4);
    r = CALL_STD(VT(ds, 0xc), ds, (uint32_t)desc, self + 4, 0);
    if (r != 0) {
        desc[1] = 0x80;
        ds = RD(GAME_VAR(uint32_t, 0x5f6d64), 4);
        r = CALL_STD(VT(ds, 0xc), ds, (uint32_t)desc, self + 4, 0);
        if (r != 0) {
            if (p3) StrRelPtr_55e340(p3);
            return 7;
        }
    }

    buf = RD(self + 4, 0);
    r = CALL_STD(VT(buf, 0x2c), buf, 0, local_54, (uint32_t)&ptr1, (uint32_t)&local_54, 0, 0, 0);
    if (r == 0x88780096) {
        buf = RD(self + 4, 0);
        CALL_STD(VT(buf, 0x50), buf);
        buf = RD(self + 4, 0);
        r = CALL_STD(VT(buf, 0x2c), buf, 0, local_54, (uint32_t)&ptr1, (uint32_t)&local_54, 0, 0, 0);
    }
    if (r != 0) {
        if (p3) StrRelPtr_55e340(p3);
        return 8;
    }

    CALL_THIS(VT(snd, 0x1c), snd, 0);
    CALL_THIS(VT(snd, 0xc), snd, ptr1, desc[2]);
    CALL_THIS(VT(snd, 4), snd);

    buf = RD(self + 4, 0);
    r = CALL_STD(VT(buf, 0x4c), buf, ptr1, local_54, 0, 0);
    if (r != 0) {
        if (p3) StrRelPtr_55e340(p3);
        return 10;
    }

    buf = RD(self + 4, 0);
    r = CALL_STD(VT(buf, 0x14), buf, (uint32_t)fmt, 0x12, 0);
    if (r == 0 && fmt[2] != 0) {
        RD(self, 0x20) = fmt[2];
    } else {
        RD(self, 0x20) = 0;
    }

    n = p4;
    vol = GAME_VAR(uint32_t, String_NoPosition);
    if (vol < n) n = vol;
    if (sbase == pstr) {
        CALL(String_Erase, sbase, n, vol);
        CALL(String_Erase, sbase, 0, 0);
    } else {
        if (n != 0 && n == p4) {
            p = p3 ? p3 : String_Empty;
            if (B8(p, -1) < 0xfe) {
                CALL(RefString_Release, sbase, 1);
                p = p3 ? p3 : String_Empty;
                RD(sbase, 4) = p;
                RD(sbase, 8) = p4;
                RD(sbase, 0xc) = p5;
                B8(p, -1) = (uint8_t)(B8(p, -1) + 1);
                goto tail;
            }
        }
        if ((uint8_t)CALL(StrBuf_Reserve, sbase, n, 1)) {
            uint32_t dst;
            p = p3 ? p3 : String_Empty;
            dst = RD(sbase, 4);
            for (i = 0; i < n; i++) B8(dst, i) = B8(p, i);
            RD(sbase, 8) = n;
            B8(RD(sbase, 4), n) = 0;
        }
    }
tail:
    q = MulDiv1000_55e340(local_54, RD(self, 0x20));
    RD(self, 0x24) = q;
    if (p3) StrRelPtr_55e340(p3);
    return 0;

okrel:
    CALL(RefString_Release, pstr, 1);
    return 0;
fail:
    CALL(RefString_Release, pstr, 1);
    return 1;
}
