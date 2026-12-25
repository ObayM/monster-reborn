#include "../decomp.h"

#define VT_(o, off) (((uint32_t *)*(uint32_t **)(o))[(off) / 4])

/* seek/resync a stream buffer to a new position under a critical section, reporting failure via virtual call 0x1c */
GAME_FN(0x490260, THISCALL, uint32_t, Music_CountPlayed, (uint8_t *self)) {
    uint32_t loc[3];
    uint32_t A, B, v, edi, r, r1, r2, r3, r4, ebx, ebp, eax;
    uint32_t obj, buf, vt;

    CALL(Lockable_Enter, (uint8_t *)ADDR(MusicLock));
    obj = FIELD(uint32_t, self, 0x54);
    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(VT_(obj, 0x10), vt, obj, &loc[0], &loc[1]);
    v = FIELD(uint32_t, self, 0x58);
    A = loc[0];
    B = loc[1];
    edi = B;
    if (edi == v) {
        CALL(Lockable_Leave, ADDR(MusicLock));
        CALL_THIS(VT_(self, 0x1c), self, 0x14);
        return 0;
    }
    if (edi > v) {
        edi = edi - v;
    } else {
        buf = FIELD(uint32_t, self, 0x50);
        r = CALL_THIS(VT_(buf, 0x18), buf);
        v = FIELD(uint32_t, self, 0x58);
        edi = r + (B - v);
    }
    buf = FIELD(uint32_t, self, 0x50);
    eax = CALL_THIS(VT_(buf, 0x10), buf);
    if (A < eax) {
        ebx = FIELD(uint32_t, self, 0x50);
        loc[2] = ebx;
        ebp = CALL_THIS(VT_(ebx, 0x10), ebx);
        eax = CALL_THIS(VT_(ebx, 0x18), ebx);
        ebp += edi;
        eax += A;
        if (ebp > eax) {
            buf = FIELD(uint32_t, self, 0x50);
            r1 = CALL_THIS(VT_(buf, 0x10), buf);
            ebx = A - r1;
            buf = FIELD(uint32_t, self, 0x50);
            r2 = CALL_THIS(VT_(buf, 0x18), buf);
            edi = r2 + ebx;
        }
    }
    buf = FIELD(uint32_t, self, 0x50);
    eax = CALL_THIS(VT_(buf, 0x10), buf);
    if (A >= eax) {
        buf = FIELD(uint32_t, self, 0x50);
        r3 = CALL_THIS(VT_(buf, 0x10), buf);
        if (r3 + edi > A) {
            buf = FIELD(uint32_t, self, 0x50);
            r4 = CALL_THIS(VT_(buf, 0x10), buf);
            edi = A - r4;
        }
    }
    {
        uint32_t p = FIELD(uint32_t, self, 0x10);
        uint32_t c = FIELD(uint32_t, p, 0x4);
        uint32_t thisp = c + (uint32_t)self + 0x10;
        uint32_t vtp = *(uint32_t *)thisp;
        uint32_t res;
        edi &= 0xfffffffc;
        res = CALL_THIS(((uint32_t *)vtp)[0x28 / 4], thisp);
        if (edi < (FIELD(uint32_t, res, 0x8) >> 1)) {
            CALL(Lockable_Leave, ADDR(MusicLock));
            CALL_THIS(VT_(self, 0x1c), self, 0x14);
            return 0;
        }
    }
    FIELD(uint32_t, self, 0x58) = B;
    buf = FIELD(uint32_t, self, 0x50);
    r = CALL_THIS(VT_(buf, 0x0c), buf, edi);
    FIELD(uint32_t, self, 0x5c) = FIELD(uint32_t, self, 0x5c) + r;
    CALL(Lockable_Leave, ADDR(MusicLock));
    if (r != 0) return 0;
    if (FIELD(uint8_t, self, 0x15) != 0) return 0;
    return 1;
}
