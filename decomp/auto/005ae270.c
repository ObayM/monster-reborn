#include "../decomp.h"

/* picks a value for a card id; some ids are blocked unless a flag is set, others get a lookup */
GAME_FN(0x5ae270, CDECLCALL, int32_t, sub_5ae270_5ae270, (uint32_t param_1, uint32_t param_2, int32_t param_3, int32_t param_4)) {
    int32_t flag = 1;
    uint32_t id;
    int32_t r;
    if ((int32_t)CALL_CDECL(0x5699c0, 0x47f) <= 0) {
        flag = param_3;
    }
    id = CALL_CDECL(0x4022e0, param_2) & 0xffff;
    switch (id) {
    case 0x4de: case 0x2da: case 0x1f3: case 0xf: case 0x77: case 0x1ff:
    case 0x455: case 0x462: case 0x4d8: case 0x534: case 0x4e6:
    case 0x536: case 0x59a: case 0x5f5:
        if (flag == 0) {
            return 0;
        }
        break;
    case 0x52e: case 0x531:
        if (flag == 0) {
            if (CALL_CDECL(0x56b220, 0x14d) != 0) {
                return 0;
            }
            if (CALL_CDECL(0x5ae220, param_2) != 0) {
                return 1;
            }
        }
        break;
    default:
        if (flag == 0) {
            if (CALL_CDECL(0x5ae220, param_2) != 0) {
                return 1;
            }
        }
        break;
    }
    {
        uint32_t a = CALL_CDECL(0x402800, param_2) & 0xffff;
        uint32_t b = CALL_CDECL(0x4027b0, param_2) & 0xffff;
        r = (int32_t)CALL_CDECL(0x5ae0a0, param_1, b, a);
    }
    if (r == -1) {
        r = param_4;
    }
    return r;
}
