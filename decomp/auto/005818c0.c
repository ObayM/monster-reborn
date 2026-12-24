#include "../decomp.h"

/* Checks an ID-dependent card condition using its flags and an optional referenced card. */
GAME_FN(0x5818c0, CDECLCALL, uint32_t, Card_CheckCondition_5818c0,
        (uint8_t *param_1, uint8_t *param_2, uint32_t param_3))
{
    uint8_t bVar1;
    uint32_t id;
    uint16_t flags;
    uint32_t selector;

    bVar1 = FIELD(uint8_t, param_1, 0x10);
    if (param_3 != 0) {
        return 0;
    }

    id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param_1, 0x00)) & 0xffffu;
    if (id - 0x470u > 0xa8u) {
        return 0;
    }

    switch (id) {
    case 0x470:
        return (FIELD(uint16_t, param_1, 0x02) & 0xfc0u) == 0x680u;

    case 0x471:
        if (param_2 != 0 &&
            ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param_2, 0x00))) == 0x16u &&
            ((uint16_t)CALL_CDECL(0x402700, (uint32_t)FIELD(uint16_t, param_2, 0x00))) == 2u) {
            return 1;
        }
        return 0;

    case 0x472:
        if (param_2 == 0) {
            return 0;
        }
        if (((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param_2, 0x00))) != 0x16u) {
            return 0;
        }
        return ((uint16_t)CALL_CDECL(0x402700, (uint32_t)FIELD(uint16_t, param_2, 0x00))) == 4u;

    case 0x473:
        if (param_2 == 0) {
            return 0;
        }
        if (((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param_2, 0x00))) != 0x15u) {
            return 0;
        }
        return ((uint16_t)CALL_CDECL(0x402700, (uint32_t)FIELD(uint16_t, param_2, 0x00))) == 4u;

    case 0x474:
    case 0x518:
        flags = FIELD(uint16_t, param_1, 0x02);
        selector = ((uint32_t)(flags >> 6)) & 0x3fu;
        if (selector == 0x0eu) {
            if ((((FIELD(uint32_t, param_1, 0x10) >> 24) & 0x0fu) == (uint32_t)(flags & 1u))) {
                return 1;
            }
        } else {
            if (selector != 0x10u) {
                return 0;
            }
            if (FIELD(uint8_t, param_1, 0x12) == (uint8_t)(flags & 1u)) {
                return 1;
            }
        }
        return 0;

    case 0x475:
        flags = FIELD(uint16_t, param_1, 0x02);
        if ((uint32_t)bVar1 != (uint32_t)(flags & 1u) &&
            (GAME_VAR(uint8_t, 0xa577fa) & 0x0eu) != 0) {
            return (flags & 0xfc0u) == 0x6c0u;
        }
        return 0;

    case 0x476:
        flags = FIELD(uint16_t, param_1, 0x02);
        if ((uint32_t)bVar1 == (uint32_t)(flags & 1u)) {
            return (flags & 0xfc0u) == 0x780u;
        }
        return 0;
    }

    return 0;
}
