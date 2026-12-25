#include "../decomp.h"

/* vector<8-byte element>::insert(pos, n, const value&) -- fill insert */
GAME_FN(0x55d580, THISCALL, void, Vector_InsertOwnedPtr, (uint32_t *self, char *pos, uint32_t n, char *val)) {
    char *end = (char *)self[2];
    if ((uint32_t)(((int32_t)self[3] - (int32_t)end) >> 3) >= n) {
        if ((uint32_t)(((int32_t)end - (int32_t)pos) >> 3) >= n) {
            if (n != 0) {
                char *dst = end;
                char *src;
                for (src = end - n * 8; src != end; src += 8) {
                    CALL(AutoPtr_MoveConstruct, dst, src);
                    dst += 8;
                }
                char *e = (char *)self[2];
                char *s = e - n * 8;
                if (pos != s) {
                    do {
                        s -= 8;
                        e -= 8;
                        CALL(OwnedPtr_MoveAssign, e, s);
                    } while (s != pos);
                }
                char *stop = pos + n * 8;
                for (; pos != stop; pos += 8) {
                    if (pos != val) {
                        uint32_t p = FIELD(uint32_t, pos, 4);
                        if (p == FIELD(uint32_t, val, 4)) {
                            *pos = *val;
                            *val = 0;
                        } else {
                            if (*pos != 0 && p != 0) {
                                CALL_THIS(*(uint32_t *)FIELD(uint32_t, p, 0), p, 1);
                            }
                            *pos = *val;
                            uint32_t q = FIELD(uint32_t, val, 4);
                            *val = 0;
                            FIELD(uint32_t, pos, 4) = q;
                        }
                    }
                }
                self[2] += n * 8;
            }
            return;
        }
        {
            char *dst = pos + n * 8;
            char *src;
            for (src = pos; src != end; src += 8) {
                CALL(AutoPtr_MoveConstruct, dst, src);
                dst += 8;
            }
        }
        char *e = (char *)self[2];
        uint32_t cnt = n - (((int32_t)e - (int32_t)pos) >> 3);
        while (cnt != 0) {
            CALL(AutoPtr_MoveConstruct, e, val);
            e += 8;
            cnt--;
        }
        char *stop = (char *)self[2];
        char *s;
        for (s = pos; s != stop; s += 8) {
            CALL(OwnedPtr_MoveAssign, s, val);
        }
        self[2] = self[2] + n * 8;
        return;
    }

    uint32_t base = self[1];
    int32_t cur;
    uint32_t m;
    if (base == 0 || (m = ((int32_t)end - (int32_t)base) >> 3, n >= m)) {
        m = n;
    }
    if (base == 0) cur = 0;
    else cur = ((int32_t)end - (int32_t)base) >> 3;
    int32_t total = (int32_t)m + cur;
    int32_t alloc = total < 0 ? 0 : total;
    char *buf = (char *)CALL(Mem_Alloc, alloc * 8);
    char *d = buf;
    char *s;
    for (s = (char *)self[1]; s != pos; s += 8) {
        CALL(AutoPtr_MoveConstruct, d, s);
        d += 8;
    }
    char *f = d;
    if (n != 0) {
        uint32_t c = n;
        do {
            CALL(AutoPtr_MoveConstruct, f, val);
            f += 8;
            c--;
        } while (c != 0);
    }
    char *g = d + n * 8;
    char *e2 = (char *)self[2];
    for (s = pos; s != e2; s += 8) {
        CALL(AutoPtr_MoveConstruct, g, s);
        g += 8;
    }
    char *oe = (char *)self[2];
    for (s = (char *)self[1]; s != oe; s += 8) {
        CALL(OwnedPtr_Destruct, s);
    }
    CALL(Mem_Free, self[1]);
    self[3] = (uint32_t)(buf + total * 8);
    uint32_t b = self[1];
    if (b != 0) {
        uint32_t k = (((int32_t)self[2] - (int32_t)b) >> 3) + n;
        self[1] = (uint32_t)buf;
        self[2] = (uint32_t)(buf + k * 8);
        return;
    }
    self[1] = (uint32_t)buf;
    self[2] = (uint32_t)(buf + n * 8);
}
