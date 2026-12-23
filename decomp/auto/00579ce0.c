#include "../decomp.h"

/* tests whether an effect condition holds for a card slot and side */
GAME_FN(0x579ce0, CDECLCALL, uint32_t, sub_579ce0_579ce0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xffu;
    uint32_t mid = (param_2 >> 8) & 0xffu;
    uint32_t parity = low & 1u;
    uint32_t base = parity * 0xd44u + mid * 0x90u;

    uint16_t w0 = *(uint16_t *)param_1;
    uint16_t w1 = *(uint16_t *)(param_1 + 2);

    uint32_t card_ref = (uint32_t)(*(uint16_t *)(0xa55d74u + base) & 0xfffu);
    uint32_t extra;
    if ((w1 & 0x3eu) <= 0x14u) {
        uint32_t off = ((w1 >> 1) & 0x1fu) * 0x90u + (w1 & 1u) * 0xd44u;
        extra = (uint32_t)*(uint16_t *)(0xa55d78u + off);
    } else {
        extra = 0;
    }

    uint16_t s3 = (uint16_t)CALL_CDECL(0x56f6f0, low, mid, extra);
    uint16_t s4 = (uint16_t)CALL_CDECL(0x56f9e0, low, mid);

    if (mid >= 5u) return 0;
    if ((*(uint32_t *)(0xa55d74u + base) & 0xfffu) == 0) return 0;
    if ((*(uint8_t *)(0xa55d7au + base) & 2u) == 0) return 0;

    uint32_t id_arg = (uint32_t)w0 | ((uint32_t)ORIG_STACK(uint16_t, 0x16) << 16);
    uint32_t id = CALL_CDECL(0x4022e0, id_arg) & 0xffffu;

    switch (id) {
    case 0x47: {
        if ((uint16_t)CALL_CDECL(0x4022e0, card_ref) != 0x115u) return 0;
        if (((uint32_t)(param_1[2] & 1u)) != low) return 0;
        return CALL_CDECL(0x56d660, low, mid, 0x47u) == 0;
    }
    case 0x12c:
    case 0x49e:
    case 0x58e:
    case 0x60e:
        return s3 == 0x0f;
    case 0x12d:
        return s4 == 2;
    case 0x12e:
        return s3 == 3;
    case 0x12f:
    case 0x136:
    case 0x138:
    case 0x139:
    case 0x140:
    case 0x290:
    case 0x291:
    case 0x412:
    case 0x424:
    case 0x4da:
    case 0x4e9:
    case 0x4ea:
    case 0x521:
    case 0x58b:
    case 0x58c:
    case 0x5a8:
    case 0x5a9:
    case 0x5aa:
    case 0x60c:
        return 1;
    case 0x130:
    case 0x131:
        return s3 == 0x0a;
    case 0x132:
    case 0x29b:
        return s4 == 1;
    case 0x133:
        return s3 == 0x0b;
    case 0x134:
        return s4 == 3;
    case 0x135:
        return s3 == 0x0d;
    case 0x137:
        return s3 == 0x11;
    case 0x13a:
        return s3 == 1;
    case 0x13b:
        return s3 == 0x13;
    case 0x13c: {
        uint32_t cid = CALL_CDECL(0x4022e0, card_ref) & 0xffffu;
        if (cid >= 0x3d && cid <= 0x3e) return 1;
        return cid == 0x4e1;
    }
    case 0x13e:
        return s3 == 0x0c;
    case 0x141:
        return s3 == 2;
    case 0x142:
        return s3 == 0x12;
    case 0x143:
        return s4 == 5;
    case 0x144:
    case 0x3c2:
        return s3 == 7;
    case 0x145:
        return s3 == 9;
    case 0x146:
        return s3 == 0x10;
    case 0x147:
        return s3 == 0x0e;
    case 0x28a:
    case 0x422:
        return ((uint32_t)(param_1[2] & 1u)) == low;
    case 0x28b:
        return (uint16_t)CALL_CDECL(0x4022e0, card_ref) == 0x16d;
    case 0x28d:
    case 0x3f4:
        return s4 == 4;
    case 0x3f5:
        return s4 == 6;
    case 0x416:
    case 0x417:
        return s3 != 7;
    case 0x42c:
    case 0x5ea:
        return ((uint32_t)(param_1[2] & 1u)) != low;
    case 0x604:
        return (uint16_t)CALL_CDECL(0x4022e0, card_ref) == 0x53b;
    default:
        return 0;
    }
}
