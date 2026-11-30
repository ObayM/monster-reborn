#include "../decomp.h"

/* tiles/strips a blit across rows via vtable callbacks, in chunks of `a9`, mirrored or not depending on a6 */
GAME_FN(0x558880, CDECLCALL, uint32_t, sub_558880, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10)) {
    int32_t cnt = (int32_t)a5;
    uint32_t *vtB;
    uint32_t A;
    uint32_t w[4];
    uint32_t r[4];
    int32_t W, D, n, total, t, i, remaining, pos, s, start, end;

    if (cnt < 1) {
        return 0;
    }
    if (cnt >= 0x100 && a7 <= 3) {
        vtB = *(uint32_t **)a2;
        switch (a7) {
        case 0:
            return CALL_THIS(vtB[3], a2, a1, a3, a4, 0, 0, a10);
        case 1:
            return CALL_THIS(vtB[2], a2, a1, a3, a4, 0, 0, a10);
        case 2:
            return CALL_THIS(vtB[8], a2, a1, a3, a4, a8, 0, 0, a10);
        default:
            return CALL_THIS(vtB[0x13], a2, a1, a3, a4, 0, 0, a10);
        }
    }

    A = a1;
    w[0] = w[1] = w[2] = w[3] = 0;
    CALL_THIS((*(uint32_t **)A)[0x38 / 4], A, (uint32_t)w, (uint32_t)&a1);
    W = (int32_t)a1;
    D = (int32_t)a9;
    n = (W + D + 1) / D;
    t = (int32_t)((uint32_t)(n + D) * (uint32_t)cnt);
    total = (int32_t)((uint32_t)t + (((uint32_t)(t >> 31)) & 0xffu)) >> 8;
    if (n <= 0) {
        return 0;
    }
    r[0] = 0;
    r[2] = w[0];
    vtB = *(uint32_t **)a2;
    remaining = total;
    pos = 0;
    i = 0;
    for (;;) {
        if (i >= total) {
            break;
        }
        s = remaining;
        if (s > D) {
            s = D;
        }
        if ((uint8_t)a6 != 0) {
            start = pos;
            end = pos + s;
        } else {
            end = W - pos;
            start = end - s;
        }
        if (end > W) {
            end = W - 1;
        }
        if (start < 0) {
            start = 0;
        }
        r[1] = (uint32_t)start;
        r[3] = (uint32_t)end;
        vtB = *(uint32_t **)a2;
        switch (a7) {
        case 0:
            CALL_THIS(vtB[3], a2, A, a3, (uint32_t)start + a4, (uint32_t)r, 0, a10);
            break;
        case 1:
            CALL_THIS(vtB[2], a2, A, a3, (uint32_t)start + a4, (uint32_t)r, 0, a10);
            break;
        case 2:
            CALL_THIS(vtB[8], a2, A, a3, (uint32_t)start + a4, a8, (uint32_t)r, 0, a10);
            break;
        case 3:
            CALL_THIS(vtB[0x13], a2, A, a3, (uint32_t)start + a4, (uint32_t)r, 0, a10);
            break;
        default:
            break;
        }
        i++;
        remaining--;
        pos += D;
        if (!(i < n)) {
            break;
        }
    }
    return 0;
}
