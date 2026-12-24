#include "../decomp.h"

/* validates a card packet, posts opcode 0x8e, and conditionally posts a follow-up event */
GAME_FN(0x575d50, CDECLCALL, uint32_t, sub_575d50, (uint8_t *param_1, uint32_t param_2, uint32_t *param_3)) {
    int32_t r = (int32_t)CALL_CDECL(0x56cb40, param_2, (uint32_t)param_3);
    if (r < 0) {
        return 0;
    }

    uint32_t side  = param_2 & 1;
    uint32_t flag  = ((param_1[2] & 1) != param_2) ? 1u : 0u;

    uint32_t card  = *(uint16_t *)param_3 & 0xfffu;
    uint8_t  tbl1  = *(uint8_t *)(0xa55d68 + side * 0xd44);
    uint32_t r1    = CALL_CDECL(0x567ad0, card);

    uint32_t val   = *param_3;
    uint32_t hi    = (((val >> 24) & 0x7f) * 2 + ((val >> 12) & 1)) & 0xffu;
    uint32_t p2    = (hi << 8) | (side | 0x1cu);
    uint32_t p3    = (((((r1 != 0 ? 1u : 0u) + 0xbu) & 0x7fu) | ((uint32_t)tbl1 << 7)) << 1) | side;

    CALL_CDECL(0x5b9170, 0x8eu, p2, p3, flag);

    uint32_t card2 = *(uint16_t *)param_3 & 0xfffu;
    uint32_t r2    = CALL_CDECL(0x567ad0, card2);
    if (r2 == 0) {
        uint32_t side2 = param_1[2] & 1;
        uint32_t card3 = *(uint16_t *)param_3 & 0xfffu;
        uint8_t  tbl2  = *(uint8_t *)(0xa55d68 + side2 * 0xd44);
        uint32_t id    = CALL_CDECL(0x4022e0, card3);
        uint16_t w2    = *(uint16_t *)(param_1 + 2);
        uint32_t p1b   = ((uint32_t)(w2 & 1) << 15) | 0x1fu;
        CALL_CDECL(0x5b9170, p1b, id, (uint32_t)tbl2, 0u);
    }
    return 1;
}
