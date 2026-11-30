#include "../decomp.h"

/* Checks whether a card id (given as a 16-bit value, plus the count in the same arg) qualifies for player p; returns a boolean */
GAME_FN(0x5ae3e0, CDECLCALL, uint32_t, sub_5ae3e0, (uint32_t p, int32_t v)) {
    uint32_t id = (uint32_t)v & 0xffff;
    uint32_t q;
    int32_t a, b, c;

    if (id >= 0x10 && id <= 0x14) return 1;

    if (v > 0) {
        if (id > 0x3f0) {
            switch (id) {
            case 0x3f2: case 0x403: case 0x405: case 0x406:
            case 0x420: case 0x425: case 0x42c:
                return 1;
            case 0x452:
                c = (int32_t)CALL_CDECL(0x5afe90, p);
                if (c > 0) return 1;
                break;
            default:
                break;
            }
        } else if (id == 0x3f0) {
            return 1;
        } else if (id > 0x23d) {
            if (id == 0x29f || id == 0x2da || id == 0x3ba) return 1;
        } else if (id == 0x23d) {
            if (v == 1) return 1;
        } else if (id > 0x150) {
            if (id == 0x15b) return 1;
        } else if (id >= 0x14f) {
            return 1;
        } else if (id == 0x2f) {
            if (v == 1) return 1;
        }
    }

    if (v < 2) return 0;

    if (id < 0x1ac) {
        if (id == 0x1ab) {
            return CALL_CDECL(0x56a8e0, p, 0x16) == 0;
        }
        if (id > 0xdf) {
            switch (id) {
            case 0x109:
                return CALL_CDECL(0x56aa50, 1 - p, 0) == 0;
            case 0x182: case 0x18c: case 0x18d: case 0x1a5:
                return CALL_CDECL(0x5699c0, 0x52b) == 0;
            default:
                return 0;
            }
        }
        if (id == 0xdf) {
            return CALL_CDECL(0x56aa50, 1 - p, 0) == 0;
        }
        switch (id) {
        case 0xf:
            c = (int32_t)CALL_CDECL(0x5afe90, p);
            return c > 0;
        case 0x27:
            q = 1 - p;
            if (CALL_CDECL(0x5699a0, q, 0x148) != 0) return 0;
            a = (int32_t)CALL_CDECL(0x56d2c0, q, 0x148);
            b = (int32_t)CALL_CDECL(0x56cbd0, q, 0x148);
            return (a + b) > 0;
        case 0x39:
            return 1;
        case 0x65:
            return CALL_CDECL(0x56a8e0, p, 0x15) == 0;
        default:
            return 0;
        }
    } else {
        if (id > 0x4de) {
            if (id != 0x52e && id != 0x531) {
                if (id == 0x76d) return 1;
                return 0;
            }
            if (CALL_CDECL(0x56b220, 0x14d) != 0) return 0;
            a = (int32_t)CALL_CDECL(0x56d2c0, p, 0x14d);
            b = (int32_t)CALL_CDECL(0x56cbd0, p, 0x14d);
            if (a + b < 1) return 0;
            return 1;
        }
        if (id == 0x4de) {
            return CALL_CDECL(0x569d90, 1 - p, 1, 0) == 0;
        }
        switch (id) {
        case 0x1e7: case 0x27a:
            return CALL_CDECL(0x5699c0, 0x52b) == 0;
        case 0x246:
            q = 1 - p;
            if (CALL_CDECL(0x5699a0, q, 0x15b) != 0) return 0;
            a = (int32_t)CALL_CDECL(0x56d2c0, q, 0x15b);
            b = (int32_t)CALL_CDECL(0x56cbd0, q, 0x15b);
            return (a + b) > 0;
        case 0x249:
            return CALL_CDECL(0x56aa50, 1 - p, 0) == 0;
        default:
            return 0;
        }
    }
}
