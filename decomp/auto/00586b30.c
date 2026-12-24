#include "../decomp.h"

/* resolves and runs a card/effect action against a unit; returns 0 */
static uint32_t cell_off_586b30(uint32_t bit, uint32_t row)
{
    return row * 0x90u + bit * 0xd44u;
}

GAME_FN(0x586b30, CDECLCALL, uint16_t, sub_586b30, (uint8_t *p1, uint8_t *p2)) {
    uint8_t *frame;
    uint8_t *tbl;
    uint16_t v;
    uint32_t off, word, id, out, bit, row, lowbyte, highbyte, r, ev, cnt;

    frame = (uint8_t *)guest_frame();
    tbl = (uint8_t *)&GAME_VAR(uint8_t, 0xa55d74);

    if ((FIELD(uint8_t, p1, 4) & 4) != 0) return 0;
    if (p2 == 0) return 0;
    v = FIELD(uint16_t, p1, 2);
    if (((FIELD(uint8_t, p2, 2) ^ (uint8_t)v) & 1) == 0) return 0;

    off = cell_off_586b30((uint32_t)v & 1u, ((uint32_t)v >> 1) & 0x1fu);
    word = (uint32_t)FIELD(uint16_t, tbl, off) & 0xfffu;
    if ((uint16_t)word != FIELD(uint16_t, p1, 0)) return 0;

    id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, p2, 0)) & 0xffffu;

    if (id > 0x426u) {
        if (id > 0x46fu) {
            if (id != 0x609u) return 0;
            goto single;
        }
        if (id >= 0x46eu) goto single;
        if (id == 0x42bu) goto loop6;
        if (id == 0x437u) goto single;
        return (id - 0x437u) & 0xffff0000u;
    }
    if (id >= 0x425u) goto loop6;
    if (id > 0x249u) {
        if (id == 0x29fu) goto loop6;
        if (id == 0x3ecu) goto single;
        return 0;
    }
    if (id == 0x249u) goto loop2;
    if (id == 0x53u || id == 0xdfu) goto single;
    return 0;

loop2:
    FIELD(uint32_t, frame, 0x1c) = 0;
    for (;;) {
        cnt = FIELD(uint32_t, frame, 0x1c);
        CALL_CDECL(0x583470, (uint32_t)(uintptr_t)p2, cnt, (uint32_t)(uintptr_t)(frame + 0x10));
        out = FIELD(uint32_t, frame, 0x10);
        lowbyte = out & 0xffu;
        highbyte = (out >> 8) & 0xffu;
        bit = lowbyte & 1u;
        off = cell_off_586b30(bit, highbyte);
        FIELD(uint32_t, frame, 0x14) = off;
        word = (uint32_t)FIELD(uint16_t, tbl, off) & 0xfffu;
        if (word != 0 && (CALL_CDECL(0x4025d0, word) & 0xffffu) == 0x15u
            && (FIELD(uint8_t, tbl, off + 6) & 2) == 0) {
            CALL_CDECL(0x575160, lowbyte, highbyte, 1);
            r = CALL_CDECL(0x578430, (uint32_t)v & 1u, word);
            ev = (r & 0xffff0000u) | ((((uint32_t)v << 15) & 0xffffu) | 0xf1u);
            CALL_CDECL(0x5b9170, ev, 0xf, 0, 0);
            CALL_CDECL(0x575160, lowbyte, highbyte, 0);
        }
        cnt = FIELD(uint32_t, frame, 0x1c) + 1u;
        FIELD(uint32_t, frame, 0x1c) = cnt;
        if (!(cnt < 2u)) break;
    }
    FIELD(uint8_t, p2, 4) = (uint8_t)(FIELD(uint8_t, p2, 4) | 0x10);
    return ((uint32_t)(uintptr_t)p2) & 0xffff0000u;

loop6:
    for (row = 5; row <= 10; row++) {
        off = cell_off_586b30((uint32_t)v & 1u, row);
        word = (uint32_t)FIELD(uint16_t, tbl, off) & 0xfffu;
        if (word != 0 && (CALL_CDECL(0x4025d0, word) & 0xffffu) == 0x15u
            && (FIELD(uint8_t, tbl, off + 6) & 2) == 0) {
            CALL_CDECL(0x575160, (uint32_t)v & 1u, row, 1);
            CALL_CDECL(0x578430, (uint32_t)v & 1u, word);
            ev = (((uint32_t)v << 15) & 0xffffu) | 0xf1u;
            CALL_CDECL(0x5b9170, ev, 0xf, 0, 0);
            CALL_CDECL(0x575160, (uint32_t)v & 1u, row, 0);
        }
    }
    FIELD(uint8_t, p2, 4) = (uint8_t)(FIELD(uint8_t, p2, 4) | 0x10);
    return ((uint32_t)(uintptr_t)p2) & 0xffff0000u;

single:
    CALL_CDECL(0x583470, (uint32_t)(uintptr_t)p2, 0, (uint32_t)(uintptr_t)(frame + 0x10));
    out = FIELD(uint32_t, frame, 0x10);
    lowbyte = out & 0xffu;
    highbyte = (out >> 8) & 0xffu;
    bit = lowbyte & 1u;
    off = cell_off_586b30(bit, highbyte);
    FIELD(uint32_t, frame, 0x14) = off;
    word = (uint32_t)FIELD(uint16_t, tbl, off) & 0xfffu;
    if (word == 0) return 0;
    if (lowbyte == ((uint32_t)v & 1u) && highbyte == (((uint32_t)v >> 1) & 0x1fu)) return 0;
    if ((CALL_CDECL(0x4025d0, word) & 0xffffu) != 0x15u) goto single_setflag;
    if ((FIELD(uint8_t, tbl, off + 6) & 2) == 0) {
        CALL_CDECL(0x575160, lowbyte, highbyte, 1);
        CALL_CDECL(0x578430, (uint32_t)v & 1u, word);
        ev = (((uint32_t)v << 15) & 0xffffu) | 0xf1u;
        CALL_CDECL(0x5b9170, ev, 0xf, 0, 0);
        CALL_CDECL(0x575160, lowbyte, highbyte, 0);
    }
    CALL_CDECL(0x577880, (uint32_t)(uintptr_t)p1, (uint32_t)v & 1u, ((uint32_t)v >> 1) & 0x1fu);
single_setflag:
    FIELD(uint8_t, p2, 4) = (uint8_t)(FIELD(uint8_t, p2, 4) | 0x10);
    return ((uint32_t)(uintptr_t)p2) & 0xffff0000u;
}
