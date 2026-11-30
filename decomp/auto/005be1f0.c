#include "../decomp.h"

static uint32_t Tbl_Get_5be1f0(uint32_t id) {
    uint32_t r = CALL_CDECL(0x402460, id);
    return *(uint16_t *)(0xa53ccc + (r & 0xffff) * 2);
}

/* Checks whether the summed 2-bit fields of a card and its linked partner card(s) are less than the value from sub_5be190 */
GAME_FN(0x5be1f0, CDECLCALL, uint32_t, Card_LinkedCheck_5be1f0, (uint32_t param)) {
    uint32_t t = *(uint16_t *)(0xa53ccc + (param & 0xffff) * 2);
    int32_t s = (int32_t)(((t >> 12) & 3) + ((t >> 10) & 3) + ((t >> 8) & 3));
    int32_t lim = (int32_t)CALL_CDECL(0x5be190, param);
    uint32_t id = CALL_CDECL(0x4022e0, param) & 0xffff;
    uint32_t a = 0, b = 0;
    int kind = 0; /* 0 none, 1 pair 8+10, 2 bit12 only, 3 quad */

    switch (id) {
    case 0x40a: a = 0x3eb; kind = 1; break;
    case 0x3eb: a = 0x40a; kind = 1; break;
    case 0x3d: a = 0x4e1; kind = 1; break;
    case 0x4e1: a = 0x3d; kind = 1; break;
    case 0x0: a = 0x7d0; kind = 1; break;
    case 0x7d0: a = 0x0; kind = 1; break;
    case 0xe: a = 0x7de; kind = 2; break;
    case 0x7de: a = 0xe; kind = 2; break;
    case 0x25: a = 0x7f5; kind = 1; break;
    case 0x7f5: a = 0x25; kind = 1; break;
    case 0x28: a = 0x7f8; kind = 1; break;
    case 0x7f8: a = 0x28; kind = 1; break;
    case 0x39: a = 0x76d; kind = 1; break;
    case 0x76d: a = 0x39; kind = 1; break;
    case 0x3f: a = 0x80f; kind = 1; break;
    case 0x80f: a = 0x3f; kind = 1; break;
    case 0x44: a = 0x814; kind = 2; break;
    case 0x814: a = 0x44; kind = 2; break;
    case 0x183: a = 0x953; kind = 1; break;
    case 0x953: a = 0x183; kind = 1; break;
    case 0x185: a = 0x955; kind = 1; break;
    case 0x955: a = 0x185; kind = 1; break;
    case 0x22: a = 0x4ba; b = 0x7f2; kind = 3; break;
    case 0x4ba: a = 0x22; b = 0x7f2; kind = 3; break;
    case 0x7f2: a = 0x22; b = 0x4ba; kind = 3; break;
    default: break;
    }

    if (kind == 1) {
        s += (int32_t)((Tbl_Get_5be1f0(a) >> 8) & 3);
        s += (int32_t)((Tbl_Get_5be1f0(a) >> 10) & 3);
    } else if (kind == 2) {
        s += (int32_t)((Tbl_Get_5be1f0(a) >> 12) & 3);
    } else if (kind == 3) {
        s += (int32_t)((Tbl_Get_5be1f0(a) >> 8) & 3);
        s += (int32_t)((Tbl_Get_5be1f0(a) >> 10) & 3);
        s += (int32_t)((Tbl_Get_5be1f0(b) >> 8) & 3);
        s += (int32_t)((Tbl_Get_5be1f0(b) >> 10) & 3);
    }
    return s < lim;
}
