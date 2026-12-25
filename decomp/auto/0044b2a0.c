#include "../decomp.h"

/* vector<SharedRef>::insert(pos, n, value) - fill insert, element size 0x10 */
static void SRVec_AssignInline_44b2a0(uint32_t d, uint32_t s) {
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, d, 0), 4), d);
    if (FIELD(uint32_t, s, 8) != 0) {
        FIELD(uint32_t, d, 8) = s;
        FIELD(uint32_t, d, 0xc) = FIELD(uint32_t, s, 0xc);
        FIELD(uint32_t, FIELD(uint32_t, s, 0xc), 8) = d;
        FIELD(uint32_t, s, 0xc) = d;
    }
    FIELD(uint32_t, d, 4) = FIELD(uint32_t, s, 4);
}

GAME_FN(0x44b2a0, THISCALL, void, Vector_InsertReplayEvents, (uint32_t self, uint32_t pos, uint32_t n, uint32_t value)) {
    uint32_t end = FIELD(uint32_t, self, 8);
    if ((uint32_t)(((int32_t)(FIELD(uint32_t, self, 0xc) - end)) >> 4) < n) {
        uint32_t begin = FIELD(uint32_t, self, 4);
        uint32_t grow;
        int32_t count, allocn;
        uint32_t nb, p, q, cur, e2, b2;
        uint32_t i;
        if (begin == 0 || n >= (uint32_t)(((int32_t)(end - begin)) >> 4))
            grow = n;
        else
            grow = (uint32_t)(((int32_t)(end - begin)) >> 4);
        if (begin == 0)
            count = (int32_t)grow;
        else
            count = (int32_t)(grow + (uint32_t)(((int32_t)(end - begin)) >> 4));
        allocn = count;
        if (allocn < 0) allocn = 0;
        nb = CALL(Mem_Alloc, (uint32_t)allocn << 4);
        cur = nb;
        for (p = FIELD(uint32_t, self, 4); p != pos; p += 0x10) {
            CALL(SharedRef_CopyReplayEvent, cur, p);
            cur += 0x10;
        }
        q = cur;
        for (i = n; i != 0; i--) {
            CALL(SharedRef_CopyReplayEvent, q, value);
            q += 0x10;
        }
        cur = (n << 4) + cur;
        e2 = FIELD(uint32_t, self, 8);
        for (p = pos; p != e2; p += 0x10) {
            CALL(SharedRef_CopyReplayEvent, cur, p);
            cur += 0x10;
        }
        e2 = FIELD(uint32_t, self, 8);
        for (p = FIELD(uint32_t, self, 4); p != e2; p += 0x10) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, p, 0), 0), p, 0);
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 4));
        b2 = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 0xc) = ((uint32_t)count << 4) + nb;
        if (b2 != 0) {
            FIELD(uint32_t, self, 4) = nb;
            FIELD(uint32_t, self, 8) = ((((uint32_t)((int32_t)(FIELD(uint32_t, self, 8) - b2) >> 4)) + n) << 4) + nb;
        } else {
            FIELD(uint32_t, self, 4) = nb;
            FIELD(uint32_t, self, 8) = (n << 4) + nb;
        }
        return;
    }
    if ((uint32_t)(((int32_t)(end - pos)) >> 4) < n) {
        uint32_t off = n << 4;
        uint32_t p, q, e, cnt;
        q = pos + off;
        for (p = pos; p != end; p += 0x10) {
            CALL(SharedRef_CopyReplayEvent, q, p);
            q += 0x10;
        }
        e = FIELD(uint32_t, self, 8);
        cnt = n - (uint32_t)(((int32_t)(e - pos)) >> 4);
        do {
            CALL(SharedRef_CopyReplayEvent, e, value);
            e += 0x10;
            cnt--;
        } while (cnt != 0);
        e = FIELD(uint32_t, self, 8);
        for (p = pos; p != e; p += 0x10) {
            CALL(SharedRef_Assign, p, value);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + off;
        return;
    }
    if (n != 0) {
        uint32_t off = n << 4;
        uint32_t src = end - off;
        uint32_t dst = end;
        uint32_t d, s, p, lim;
        while (src != end) {
            CALL(SharedRef_CopyReplayEvent, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        d = FIELD(uint32_t, self, 8);
        s = d - off;
        if (pos != s) {
            do {
                s -= 0x10;
                d -= 0x10;
                if (d != s)
                    SRVec_AssignInline_44b2a0(d, s);
            } while (s != pos);
        }
        lim = pos + off;
        for (p = pos; p != lim; p += 0x10) {
            if (p != value)
                SRVec_AssignInline_44b2a0(p, value);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + off;
    }
}
