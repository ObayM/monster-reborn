#include "../decomp.h"

/* checks whether a card pair satisfies a duel/activation condition */
GAME_FN(0x580960, CDECLCALL, uint32_t, Duel_CheckCondition_580960, (uint8_t *param1, uint8_t *param2, uint32_t param3))
{
    uint16_t p2flags;
    uint16_t id;
    uint32_t idx;

    if (param3 != 0)
        return 0;
    if (param2 == 0)
        return 0;

    p2flags = FIELD(uint16_t, param2, 2);
    if ((uint32_t)(p2flags & 0x3e) > 0x14)
        return 0;
    if ((p2flags & 0x3000) != 0)
        return 0;

    if ((uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x603)
        return 0;

    id = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param1, 0));

    if (id > 0x426) {
        if (id > 0x5f5) {
            if (id != 0x5fb)
                return 0;
            if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param2, 0)) != 0x16)
                return 0;
            return CALL_CDECL(0x567c90, (uint32_t)param2) != 0;
        }

        if (id == 0x5f5) {
            uint16_t p1flags = FIELD(uint16_t, param1, 2);
            uint32_t combo1 = ((uint32_t)(p1flags >> 14) & 1) ^ ((uint32_t)p1flags & 1);
            uint16_t p2f;

            if ((uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1) != 1 - combo1)
                return 0;

            p2f = FIELD(uint16_t, param2, 2);
            uint32_t combo2 = ((uint32_t)(p2f >> 14) & 1) ^ ((uint32_t)p2f & 1);
            if (combo2 == combo1)
                return 0;

            if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param2, 0)) != 0x16)
                return 0;

            p1flags = FIELD(uint16_t, param1, 2);
            return CALL_CDECL(0x56a140,
                              ((uint32_t)(p1flags >> 14) & 1) ^ ((uint32_t)p1flags & 1),
                              (uint32_t)(p1flags & 1),
                              (uint32_t)((p1flags >> 1) & 0x1f));
        }

        if (id == 0x4df) {
            if (CALL_CDECL(0x567f80, (uint32_t)FIELD(uint16_t, param2, 0)) == 0)
                return 0;

            id = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0));
            if ((uint32_t)id - 0x3f6 > 0x3f)
                return 1;

            switch (id) {
            case 0x3f6:
            case 0x42e:
            case 0x42f:
            case 0x435:
                idx = FIELD(uint8_t, param1, 2) & 1;
                return FIELD(uint8_t, (uint8_t *)0xa55d68, idx * 0xd44) != 0;
            case 0x401:
                idx = (FIELD(uint8_t, param1, 2) & 1) ^ 1;
                return FIELD(uint8_t, (uint8_t *)0xa55d68, idx * 0xd44) != 0;
            default:
                return 1;
            }
        }

        if (id == 0x529) {
            if (((FIELD(uint8_t, param1, 2) ^ FIELD(uint8_t, param2, 2)) & 1) == 0)
                return 0;
            return (uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x16;
        }

        return 0;
    }

    if (id == 0x426) {
        if (((FIELD(uint8_t, param1, 2) ^ FIELD(uint8_t, param2, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x29f;
    }

    idx = (uint32_t)id - 0x3fb;
    if (idx > 0xb)
        return 0;

    switch (idx) {
    case 0:
        if (((FIELD(uint8_t, param1, 2) ^ FIELD(uint8_t, param2, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x14f;
    case 2:
        if (((FIELD(uint8_t, param1, 2) ^ FIELD(uint8_t, param2, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x3f0;
    case 3:
        if (((FIELD(uint8_t, param1, 2) ^ FIELD(uint8_t, param2, 2)) & 1) == 0)
            return 0;
        return (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, param2, 0)) == 0x150;
    case 0xa:
        if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param2, 0)) != 0x16)
            return 0;
        return CALL_CDECL(0x57f130, (uint32_t)(FIELD(uint8_t, param1, 2) & 1), 1, 0, 0, 0) != 0;
    case 0xb:
        if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)FIELD(uint16_t, param2, 0)) != 0x15)
            return 0;
        idx = FIELD(uint8_t, param1, 2) & 1;
        return FIELD(uint16_t, (uint8_t *)0xa55d64, idx * 0xd44) > 1000;
    default:
        return 0;
    }
}
