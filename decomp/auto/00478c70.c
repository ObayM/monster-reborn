#include "../decomp.h"

/* vector-like insert of n copies of *val at pos; 16-byte elements, header: begin at 4, end at 8, cap at 0xc */
static void Elem_CopyAssign_478c70(uint32_t *d, uint32_t *s) {
    CALL_THIS(((uint32_t *)*d)[1], d);
    if (s[2] != 0) {
        d[2] = (uint32_t)s;
        d[3] = s[3];
        FIELD(uint32_t, s[3], 8) = (uint32_t)d;
        s[3] = (uint32_t)d;
    }
    d[1] = s[1];
}

GAME_FN(0x478c70, THISCALL, void, Vector_InsertNumberRefs, (uint32_t *self, uint8_t *pos, uint32_t n, uint8_t *val)) {
    uint8_t *end = (uint8_t *)self[2];
    if ((uint32_t)((int32_t)(self[3] - (uint32_t)end) >> 4) < n) {
        uint32_t begin = self[1];
        uint32_t grow, size, total, alloc;
        uint8_t *buf, *p, *dst;
        if (begin == 0 || n >= (uint32_t)((int32_t)((uint32_t)end - begin) >> 4))
            grow = n;
        else
            grow = (uint32_t)((int32_t)((uint32_t)end - begin) >> 4);
        if (begin == 0)
            size = 0;
        else
            size = (uint32_t)((int32_t)((uint32_t)end - begin) >> 4);
        total = grow + size;
        alloc = ((int32_t)total < 0) ? 0 : total;
        buf = (uint8_t *)CALL(Mem_Alloc, alloc << 4);
        dst = buf;
        for (p = (uint8_t *)self[1]; p != pos; p += 0x10) {
            CALL(SharedRef_CopyNumber, dst, p);
            dst += 0x10;
        }
        {
            uint8_t *q = dst;
            uint32_t c;
            for (c = n; c != 0; c--) {
                CALL(SharedRef_CopyNumber, q, val);
                q += 0x10;
            }
        }
        dst = n * 0x10 + dst;
        end = (uint8_t *)self[2];
        for (p = pos; p != end; p += 0x10) {
            CALL(SharedRef_CopyNumber, dst, p);
            dst += 0x10;
        }
        {
            uint8_t *e = (uint8_t *)self[2];
            for (p = (uint8_t *)self[1]; p != e; p += 0x10)
                CALL_THIS(((uint32_t *)*(uint32_t *)p)[0], p, 0);
        }
        CALL(Mem_Free, self[1]);
        begin = self[1];
        self[3] = total * 0x10 + (uint32_t)buf;
        if (begin == 0) {
            self[1] = (uint32_t)buf;
            self[2] = n * 0x10 + (uint32_t)buf;
        } else {
            self[1] = (uint32_t)buf;
            self[2] = ((((uint32_t)((int32_t)(self[2] - begin) >> 4)) + n) * 0x10) + (uint32_t)buf;
        }
        return;
    }

    if ((uint32_t)((int32_t)((uint32_t)end - (uint32_t)pos) >> 4) < n) {
        uint32_t bytes = n * 0x10;
        uint8_t *dst = pos + bytes;
        uint8_t *p;
        uint8_t *e;
        uint32_t cnt;
        for (p = pos; p != end; p += 0x10) {
            CALL(SharedRef_CopyNumber, dst, p);
            dst += 0x10;
        }
        e = (uint8_t *)self[2];
        cnt = n - (uint32_t)((int32_t)((uint32_t)e - (uint32_t)pos) >> 4);
        while (cnt != 0) {
            CALL(SharedRef_CopyNumber, e, val);
            e += 0x10;
            cnt--;
        }
        e = (uint8_t *)self[2];
        for (p = pos; p != e; p += 0x10)
            CALL(SharedRef_Assign, p, val);
        self[2] = self[2] + bytes;
        return;
    }

    if (n == 0)
        return;
    {
        uint32_t bytes = n * 0x10;
        uint8_t *src = end - bytes;
        uint8_t *dst = end;
        uint8_t *s, *d, *p, *lim;
        while (src != end) {
            CALL(SharedRef_CopyNumber, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        d = (uint8_t *)self[2];
        s = d - bytes;
        if (pos != s) {
            do {
                s -= 0x10;
                d -= 0x10;
                if (d != s)
                    Elem_CopyAssign_478c70((uint32_t *)d, (uint32_t *)s);
            } while (s != pos);
        }
        lim = pos + bytes;
        for (p = pos; p != lim; p += 0x10) {
            if (p != val)
                Elem_CopyAssign_478c70((uint32_t *)p, (uint32_t *)val);
        }
        self[2] = self[2] + bytes;
    }
}
