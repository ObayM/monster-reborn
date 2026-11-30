#include "../decomp.h"

/* Queue a game event record (opcode + 3 words) into the 0x100-entry log and dispatch it via 0x449d50 */
GAME_FN(0x5b9170, CDECLCALL, void, Event_Post_5b9170, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint16_t rec[4];
    uint16_t a, b, c, d;
    uint32_t t, r;

    if ((GAME_VAR(uint32_t, 0xa54e5c) & 0x180) == 0x80)
        return;

    a = (uint16_t)p1;
    b = (uint16_t)p2;
    c = (uint16_t)p3;
    d = (uint16_t)p4;

    switch (p1 & 0xfff) {
    case 0x60:
        r = CALL_CDECL(0x5c3c02);
        b = (uint16_t)r;
        c = (uint16_t)(r >> 16);
        break;
    case 100: case 0x65: case 0x66: case 0x67: case 0x68: case 0x6a: case 0x6b:
    case 0x7d: case 0x7e: case 0xc2: case 0xcb: case 0xd2: case 0xd3: case 0xd4:
    case 0xd7: case 0xdc: case 0xdd: case 0xde:
        t = ((p3 & 0xffff) << 16) | (p2 & 0xffff);
        r = CALL_CDECL(0x4022e0, t & 0xfff);
        t = (r & 0xfff) | (t & 0xfffff000);
        b = (uint16_t)t;
        c = (uint16_t)(t >> 16);
        break;
    case 0x71: case 0x77: case 0xa5: case 0xa6: case 0xaa:
        t = ((p4 & 0xffff) << 16) | (p3 & 0xffff);
        r = CALL_CDECL(0x4022e0, t & 0xfff);
        t = (r & 0xfff) | (t & 0xfffff000);
        c = (uint16_t)t;
        d = (uint16_t)(t >> 16);
        break;
    default:
        break;
    }

    if (GAME_VAR(uint16_t, 0xa558a8) < 0x100) {
        GAME_VAR(uint16_t, 0xa550a8 + (GAME_VAR(uint32_t, 0xa558a8) & 0xffff) * 8) = a;
        GAME_VAR(uint16_t, 0xa550aa + (GAME_VAR(uint32_t, 0xa558a8) & 0xffff) * 8) = b;
        GAME_VAR(uint16_t, 0xa550ac + (GAME_VAR(uint32_t, 0xa558a8) & 0xffff) * 8) = c;
        GAME_VAR(uint16_t, 0xa550ae + (GAME_VAR(uint32_t, 0xa558a8) & 0xffff) * 8) = d;
        GAME_VAR(uint16_t, 0xa558a8) = GAME_VAR(uint16_t, 0xa558a8) + 1;
    }

    rec[3] = d;
    rec[2] = c;
    rec[0] = a;
    rec[1] = b;
    CALL_CDECL(0x449d50, rec);
}
