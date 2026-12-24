#include "../decomp.h"

/* CRT _ioinit: allocates the lowio handle table, inherits handles from STARTUPINFO, sets up stdin/stdout/stderr */
GAME_FN(0x5cb459, CDECLCALL, uint32_t, _ioinit_5cb459, (void)) {
    uint8_t si[0x44];
    uint32_t p, q, *slot;
    int32_t count, i;
    uint8_t *flags;
    uint32_t hptr;
    int32_t idx;

    p = CALL_CDECL(0x5c5b32, 0x480);
    if (p == 0) {
        CALL_CDECL(0x5c5f60, 0x1b);
    }
    GAME_VAR(uint32_t, 0xa585c0) = p;
    GAME_VAR(int32_t, 0xa586c0) = 0x20;
    while (p < GAME_VAR(uint32_t, 0xa585c0) + 0x480) {
        FIELD(uint8_t, p, 4) = 0;
        FIELD(uint32_t, p, 0) |= 0xffffffff;
        FIELD(uint32_t, p, 8) = 0;
        FIELD(uint8_t, p, 5) = 10;
        p += 0x24;
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da144), (uint32_t)si);

    if (FIELD(uint16_t, si, 0x32) != 0 && FIELD(uint32_t, si, 0x34) != 0) {
        uint32_t res = FIELD(uint32_t, si, 0x34);
        count = FIELD(int32_t, res, 0);
        flags = (uint8_t *)(res + 4);
        hptr = (uint32_t)flags + count;
        if (count >= 0x800) count = 0x800;
        if (GAME_VAR(int32_t, 0xa586c0) < count) {
            slot = (uint32_t *)0xa585c4;
            for (;;) {
                q = CALL_CDECL(0x5c5b32, 0x480);
                if (q == 0) {
                    count = GAME_VAR(int32_t, 0xa586c0);
                    break;
                }
                GAME_VAR(int32_t, 0xa586c0) += 0x20;
                *slot = q;
                while (q < *slot + 0x480) {
                    FIELD(uint8_t, q, 4) = 0;
                    FIELD(uint32_t, q, 0) |= 0xffffffff;
                    FIELD(uint32_t, q, 8) = 0;
                    FIELD(uint8_t, q, 5) = 10;
                    q += 0x24;
                }
                slot++;
                if (!(GAME_VAR(int32_t, 0xa586c0) < count)) break;
            }
        }
        idx = 0;
        if (count > 0) {
            do {
                uint32_t h = FIELD(uint32_t, hptr, 0);
                if (h != 0xffffffff && (*flags & 1) &&
                    ((*flags & 8) || CALL_STD(GAME_VAR(uint32_t, 0x5da0d0), h) != 0)) {
                    uint32_t base = GAME_VAR(uint32_t, 0xa585c0 + ((idx >> 5) * 4));
                    uint32_t e = base + (idx & 0x1f) * 0x24;
                    FIELD(uint32_t, e, 0) = FIELD(uint32_t, hptr, 0);
                    FIELD(uint8_t, e, 4) = *flags;
                }
                hptr += 4;
                idx++;
                flags++;
            } while (idx < count);
        }
    }

    for (i = 0; i < 3; i++) {
        uint32_t e = GAME_VAR(uint32_t, 0xa585c0) + i * 0x24;
        if (FIELD(uint32_t, e, 0) == 0xffffffff) {
            uint32_t h, t, which;
            FIELD(uint8_t, e, 4) = 0x81;
            if (i == 0) which = 0xfffffff6;
            else which = (i != 1) ? 0xfffffff4 : 0xfffffff5;
            h = CALL_STD(GAME_VAR(uint32_t, 0x5da0d4), which);
            if (h != 0xffffffff) {
                t = CALL_STD(GAME_VAR(uint32_t, 0x5da0d0), h);
                if (t != 0) {
                    t &= 0xff;
                    FIELD(uint32_t, e, 0) = h;
                    if (t != 2) {
                        if (t == 3) FIELD(uint8_t, e, 4) |= 8;
                        continue;
                    }
                }
            }
            FIELD(uint8_t, e, 4) |= 0x40;
        } else {
            FIELD(uint8_t, e, 4) |= 0x80;
        }
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da0d8), GAME_VAR(uint32_t, 0xa586c0));
}
