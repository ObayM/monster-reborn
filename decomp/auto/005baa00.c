#include "../decomp.h"

/* dispatch on a type code to one of three handler/validation functions */
GAME_FN(0x5baa00, CDECLCALL, uint32_t, sub_5baa00, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t res;

    switch (param_3) {
    case 0:
    case 5:
        res = CALL_CDECL(0x57e2b0, param_1, GAME_VAR(uint32_t, 0xa54e5c) & 1u, param_2, param_3 + param_4);
        if (res != 0)
            return (res & 0xFFFF0000u) | 8u;
        return 0;

    case 0xb:
        res = CALL_CDECL(0x57e3c0, param_1, param_2, param_4);
        if (res != 0)
            return (res & 0xFFFF0000u) | 8u;
        return 0;

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        return CALL_CDECL(0x5a0010, param_2, param_3);

    default:
        return param_3 & 0xFFFF0000u;
    }
}
