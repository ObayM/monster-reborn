#include "../decomp.h"

/* checks a card/condition against a type code (p3) for a given side (p1) */
GAME_FN(0x5976f0, CDECLCALL, uint32_t, sub_5976f0_5976f0, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t id;
    uint32_t bit;
    switch (p3) {
    case 1:
        bit = ((((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (p1 & 31)) & 1);
        if (bit) return 1;
        if (p1 == (GAME_VAR(uint8_t, 0xa577fa) & 1)) return 0;
        return ((uint16_t)CALL_CDECL(0x4025d0, p2) == 0x15) ? 1 : 0;
    case 3:
        bit = ((((GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3) >> (p1 & 31)) & 1);
        if (bit) return 1;
        return (p1 != (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1)) ? 1 : 0;
    case 5:
    case 6:
        id = CALL_CDECL(0x4022e0, p2) & 0xffff;
        if (id > 0x3c9) {
            if (id == 0x3ea || id == 0x591) return 1;
        } else {
            if (id == 0x3c9 || id == 0x2a8 || id == 0x2a9) return 1;
        }
        return CALL_CDECL(0x402690, p2) != 0 ? 1 : 0;
    case 7:
        id = CALL_CDECL(0x4022e0, p2) & 0xffff;
        if (id == 0x3c9 || id == 0x52d || id == 0x591) return 1;
        return CALL_CDECL(0x402690, p2) != 0 ? 1 : 0;
    case 8:
        return ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x52d) ? 1 : 0;
    case 0xd:
    case 0xe:
    case 0x13:
    case 0x14:
    case 0x15:
        return CALL_CDECL(0x5683f0, p2, p3);
    case 0x10:
        id = CALL_CDECL(0x4022e0, p2) & 0xffff;
        return (id == 0x474 || id == 0x518) ? 1 : 0;
    case 0x12:
        return 1;
    case 0x16:
        if (p1 == (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1)) return 0;
        return ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x3f9) ? 1 : 0;
    case 0x1a:
        return ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x470) ? 1 : 0;
    case 0x1b:
        return ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x475) ? 1 : 0;
    case 0x1c:
        id = CALL_CDECL(0x4022e0, p2) & 0xffff;
        return (id == 0x46e || id == 0x46f || id == 0x47d || id == 0x515) ? 1 : 0;
    case 0x1e:
        return ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x476) ? 1 : 0;
    default:
        return 0;
    }
}
