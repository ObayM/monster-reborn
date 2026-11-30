#include "../decomp.h"

typedef struct DStr {
    uint32_t alloc; /* 0x00 */
    char *ptr;      /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t res;   /* 0x0c */
} DStr;
_Static_assert(offsetof(DStr, ptr) == 4 && offsetof(DStr, len) == 8, "DStr");

/* measures wrapped text into a rect, returns status (negated result of the char reader on success) */
GAME_FN(0x45a310, THISCALL, int32_t, sub_45a310_45a310, (uint8_t *self, uint32_t *rect)) {
    DStr S;
    int32_t loc[4];
    uint32_t T[19];
    uint8_t b1;
    uint32_t n, i, r, p;
    int32_t esi;
    uint8_t *edi;
    int32_t w;

    FIELD(uint8_t, self, 4) = 0;
    FIELD(uint32_t, self, 0x37c) = 0;
    *(uint8_t *)&S = (uint8_t)(uint32_t)rect;
    CALL_THIS(0x402850, &S, 0);

    n = 0;
    while (((const char *)0x5f23d4)[n] != 0) n++;
    if ((uint8_t)CALL_THIS(0x402980, &S, n, 1)) {
        for (i = 0; i < n; i++) S.ptr[i] = ((const char *)0x5f23d4)[i];
        S.len = n;
        S.ptr[n] = 0;
    }
    b1 = 0;
    r = CALL_THIS(0x45a610, self, loc);
    loc[3] = (int32_t)r;
    if (r != 0) {
        CALL_THIS(0x402850, &S, 1);
        return (int32_t)r;
    }
    for (;;) {
        uint32_t lim = GAME_VAR(uint32_t, 0x5da354);
        n = 0;
        while (((char *)loc)[n] != 0) n++;
        if (!(lim - S.len > n)) CALL_CDECL(0x5c1ad6);
        if (n != 0) {
            uint32_t newlen = S.len + n;
            if ((uint8_t)CALL_THIS(0x402980, &S, newlen, 0)) {
                char *d = S.ptr + S.len;
                for (i = 0; i < n; i++) d[i] = ((char *)loc)[i];
                CALL_THIS(0x402960, &S, newlen);
            }
        }
        if (loc[0] == 0x20 || loc[0] == 0x2d) {
            if (b1) goto chk;
        } else {
            b1 = 1;
        chk:
            if (loc[0] == 0x20 || loc[0] == 0x2d || **(char **)(self + 0xe4) == 0x3c) break;
        }
        r = CALL_THIS(0x45a610, self, loc);
        loc[3] = (int32_t)r;
        if (r != 0) break;
    }

    edi = self + 0x7c;
    CALL_THIS(0x544940, T);
    p = S.ptr ? (uint32_t)S.ptr : 0x5da40c;
    CALL_THIS(0x45aab0, self, T, edi, p);
    esi = FIELD(int32_t, edi, 0x20);
    CALL_THIS(0x544b20, T, esi);
    r = CALL_THIS(0x545350, T, &loc[1], &loc[2]);
    while (r == 0) {
        w = loc[1];
        esi--;
        if (esi == 1 || w < FIELD(int32_t, edi, 4)) {
            char *q;
            CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), rect, 0, 0, w, loc[2]);
            if (S.len == 1) {
                q = S.ptr;
                if (q) {
                    uint8_t c = (uint8_t)q[-1];
                    if (c != 0 && c != 0xff) {
                        CALL_THIS(0x402980, &S, 1, 0);
                        q = S.ptr;
                    }
                    if (q) {
                        q[-1] = (char)0xff;
                        q = S.ptr;
                    }
                } else {
                    q = (char *)0x5da40c;
                }
                FIELD(int32_t, self, 0x37c) = (int32_t)*q;
            }
            esi = -loc[3];
            CALL_THIS(0x544a40, T);
            q = S.ptr;
            if (q) {
                uint8_t c = (uint8_t)q[-1];
                if (c != 0 && c != 0xff) {
                    q[-1] = (char)(c - 1);
                } else {
                    CALL_CDECL(0x54a2d0, q - 1);
                }
            }
            return esi;
        }
        CALL_THIS(0x544b20, T, esi);
        r = CALL_THIS(0x545350, T, &loc[1], &loc[2]);
    }
    CALL_THIS(0x544a40, T);
    if (S.ptr) {
        char *q = S.ptr;
        uint8_t c = (uint8_t)q[-1];
        if (c != 0 && c != 0xff) {
            q[-1] = (char)(c - 1);
            return 3;
        }
        CALL_CDECL(0x54a2d0, q - 1);
    }
    return 3;
}
