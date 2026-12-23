#include "../decomp.h"

/* resolves a locale name (including the special "C" case), updates locale globals, and writes results to outputs */
GAME_FN(0x5c4a82, CDECLCALL, uint32_t, sub_5c4a82,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    /* original stack buffer at [ebp-0x88]; esp after prologue is ebp-0x94, so offset 0xc */
    uint8_t *local = (uint8_t *)guest_frame() + 0xc;

    if (param_1 == 0) {
        return 0;
    }

    if (((uint8_t *)param_1)[0] == 0x43 && ((uint8_t *)param_1)[1] == 0) {
        ((uint8_t *)param_2)[1] = 0;
        ((uint8_t *)param_2)[0] = 0x43;
        if (param_3 != 0) {
            ((uint16_t *)param_3)[0] = 0;
            ((uint16_t *)param_3)[1] = 0;
            ((uint16_t *)param_3)[2] = 0;
        }
        if (param_4 != 0) {
            *(uint32_t *)param_4 = 0;
        }
        return param_2;
    }

    if (CALL_CDECL(0x5c6f80, 0x5f0cecu, param_1) != 0) {
        if (CALL_CDECL(0x5c6f80, 0x5f0c68u, param_1) != 0) {
            if (CALL_CDECL(0x5c4bbf, (uint32_t)local, param_1) != 0) {
                return 0;
            }
            if (CALL_CDECL(0x5c92a0, (uint32_t)local, 0xa53910u, (uint32_t)local) == 0) {
                return 0;
            }
            GAME_VAR(uint32_t, 0xa53918) = (uint32_t)GAME_VAR(uint16_t, 0xa53914);
            CALL_CDECL(0x5c4c8b, 0x5f0cecu, (uint32_t)local);
            if (((uint8_t *)param_1)[0] == 0) {
                CALL_CDECL(0x5c91b0, 0x5f0c68u, 0x5f0cecu);
            } else {
                CALL_CDECL(0x5c91b0, 0x5f0c68u, param_1);
            }
        }
    }

    if (param_3 != 0) {
        CALL_CDECL(0x5c6110, param_3, 0xa53910u, 6);
    }
    if (param_4 != 0) {
        CALL_CDECL(0x5c6110, param_4, 0xa53918u, 4);
    }
    CALL_CDECL(0x5c91b0, param_2, 0x5f0cecu);
    return 0x5f0cecu;
}
