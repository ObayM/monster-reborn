#include "../decomp.h"

/* fills a rectangle (or runs a per-format draw helper) on a surface, chosen by the mode at +0x74 */
GAME_FN(0x4b1160, THISCALL, uint32_t, Surface_FillRect_4b1160, (uint8_t *self, uint32_t param)) {
    uint32_t buf[4];
    int32_t *rc;
    uint32_t v;

    if (CALL_THIS(0x4ac200, self) != 0) {
        return 1;
    }

    switch (FIELD(uint32_t, self, 0x74)) {
    case 3:
    case 4: {
        uint16_t c = FIELD(uint16_t, self, 0x70);
        uint32_t d = ((uint32_t)c << 16) | c;
        int32_t left, top, right, bottom, w, n8, r, words, rows, pitch;
        int odd, tail;
        uint8_t *base, *rowp, *p;
        rc = (int32_t *)CALL_THIS(0x496c10, self + 0xc, buf, param);
        pitch = FIELD(int32_t, self, 0x14);
        base = FIELD(uint8_t *, self, 0x10);
        left = rc[0]; top = rc[1]; right = rc[2]; bottom = rc[3];
        w = right - left;
        odd = left & 1;
        if (odd) w--;
        n8 = w >> 3;
        r = w & 7;
        tail = r & 1;
        words = r >> 1;
        if (top < bottom) {
            rows = bottom - top;
            rowp = base + top * pitch + left * 2;
            do {
                p = rowp;
                if (odd) {
                    FIELD(uint16_t, p, 0) = c;
                    p += 2;
                }
                if (n8 > 0) {
                    int32_t k = n8;
                    do {
                        FIELD(uint32_t, p, 0) = d;
                        FIELD(uint32_t, p, 4) = d;
                        FIELD(uint32_t, p, 8) = d;
                        FIELD(uint32_t, p, 12) = d;
                        p += 16;
                        k--;
                    } while (k != 0);
                }
                if (words > 0) {
                    int32_t k;
                    for (k = 0; k < words; k++) {
                        FIELD(uint32_t, p, k * 4) = d;
                    }
                    p += words * 4;
                }
                if (tail) {
                    FIELD(uint16_t, p, 0) = c;
                }
                rowp += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case 5: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        int32_t left, top, right, bottom, n8, r, rows, pitch;
        uint8_t *base, *rowp, *p;
        v = FIELD(uint32_t, self, 0x70);
        src[0] = (uint8_t)v;
        src[1] = (uint8_t)(v >> 8);
        src[2] = (uint8_t)(v >> 16);
        CALL_THIS(0x4b1720, col, src);
        rc = (int32_t *)CALL_THIS(0x496c10, self + 0xc, buf, param);
        pitch = FIELD(int32_t, self, 0x14);
        base = FIELD(uint8_t *, self, 0x10);
        left = rc[0]; top = rc[1]; right = rc[2]; bottom = rc[3];
        n8 = (right - left) >> 3;
        r = (right - left) & 7;
        if (top < bottom) {
            rows = bottom - top;
            rowp = base + top * pitch + left * 3;
            do {
                p = rowp;
                if (n8 > 0) {
                    int32_t k = n8;
                    do {
                        CALL_THIS(0x4b1720, p, col);
                        CALL_THIS(0x4b1720, p + 3, col);
                        CALL_THIS(0x4b1720, p + 6, col);
                        CALL_THIS(0x4b1720, p + 9, col);
                        CALL_THIS(0x4b1720, p + 12, col);
                        CALL_THIS(0x4b1720, p + 15, col);
                        CALL_THIS(0x4b1720, p + 18, col);
                        CALL_THIS(0x4b1720, p + 21, col);
                        p += 24;
                        k--;
                    } while (k != 0);
                }
                if (r > 0) {
                    int32_t k = r;
                    do {
                        CALL_THIS(0x4b1720, p, col);
                        p += 3;
                        k--;
                    } while (k != 0);
                }
                rowp += pitch;
                rows--;
            } while (rows != 0);
        }
        break;
    }
    case 6: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t col[4] = {0, 0, 0, 0};
        uint32_t a0, a2;
        v = FIELD(uint32_t, self, 0x70);
        src[0] = (uint8_t)v;
        src[1] = (uint8_t)(v >> 8);
        src[2] = (uint8_t)(v >> 16);
        CALL_THIS(0x4b1740, col, src);
        a0 = (param & 0xffffffu) | (((uint32_t)(uintptr_t)(self + 0xc)) & 0xff000000u);
        a2 = (uint32_t)col[0] | ((uint32_t)col[1] << 8) | ((uint32_t)col[2] << 16);
        CALL_CDECL(0x4c2a30, a0, self + 0xc, a2, param);
        break;
    }
    case 7:
    case 8:
        CALL_CDECL(0x4c2c20, param, self + 0xc, FIELD(uint32_t, self, 0x70), param);
        break;
    case 10:
    case 11: {
        uint8_t src[4] = {0, 0, 0, 0};
        uint8_t dst[4] = {0, 0, 0, 0};
        uint32_t c;
        if (FIELD(uint32_t, self, 0x74) == 10) {
            v = FIELD(uint16_t, self, 0x70);
        } else {
            v = FIELD(uint16_t, self, 0x70);
        }
        src[0] = (uint8_t)v;
        src[1] = (uint8_t)(v >> 8);
        src[2] = (uint8_t)(v >> 16);
        CALL_THIS(0x4b1700, dst, src);
        c = (uint32_t)dst[0] | ((uint32_t)dst[1] << 8) | ((uint32_t)dst[2] << 16);
        CALL_CDECL(0x4c2b30, param, self + 0xc, c, param);
        break;
    }
    case 12:
    case 13:
        v = FIELD(uint32_t, self, 0x70) & 0xffffffu;
        CALL_CDECL(0x4c2c20, param, self + 0xc, v, param);
        break;
    default:
        break;
    }

    CALL_THIS(0x4ac2b0, self);
    return 0;
}
