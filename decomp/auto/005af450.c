#include "../decomp.h"

/* Finds a free/valid slot on a field side, trying random candidate slots and filtering by type */
GAME_FN(0x5af450, CDECLCALL, int32_t, Field_FindFirstValid_5af450,
        (uint32_t side, int32_t useFilter1, int32_t excludeType16, int32_t requireType16))
{
    int32_t slot;
    uint32_t a;

    if (CALL_CDECL(0x57f130, side, 1, 0, useFilter1, requireType16) == 0)
        return -1;

    slot = (int32_t)CALL_CDECL(0x5af370, side);
    a = side & 1;
    if (slot < 0)
        slot = (int32_t)CALL_CDECL(0x5bddb0, (uint32_t)((uint8_t *)0xa55d68)[3396u * a]);

    for (;;) {
        uint32_t flag = 1;
        uint32_t idx = (uint32_t)slot + 849u * a;
        uint32_t *key = &((uint32_t *)0xa56434)[idx];
        uint32_t value = *key & 0xfff;

        if (useFilter1 != 0) {
            if (CALL_CDECL(0x402690, value) == 0)
                flag = 0;
        }
        if (requireType16 != 0) {
            if ((uint16_t)CALL_CDECL(0x4025d0, value) != 0x16)
                flag = 0;
        }
        if (excludeType16 != 0) {
            if ((uint16_t)CALL_CDECL(0x4025d0, value) == 0x16)
                flag = 0;
        }
        if (CALL_CDECL(0x570be0, side, key) == 0 && flag != 0)
            break;

        slot = (int32_t)CALL_CDECL(0x5bddb0, (uint32_t)((uint8_t *)0xa55d68)[3396u * a]);
    }
    return slot;
}
