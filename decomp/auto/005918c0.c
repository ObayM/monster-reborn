#include "../decomp.h"

/* Maps a card's ID (plus a 0/1/2 slot selector) to an entry in two ID tables and converts it to an int ID */
GAME_FN(0x5918c0, CDECLCALL, uint32_t, sub_5918c0, (uint32_t param_1, uint32_t param_2)) {
    int flag = GAME_VAR(uint8_t, 0x5f2478) & 1;
    uint32_t v = CALL_CDECL(0x4022e0, param_1);
    if ((uint16_t)param_1 > 0x45b && flag) {
        v = (param_1 & 0xffff0000u) | (v & 0xffffu);
    }
    if ((uint16_t)v >= 0x7d0) {
        v += 0xf830;
    }
    uint32_t sel = param_2 & 0xffff;

    for (uint32_t esi = 0; esi < 52; esi++) {
        uint32_t edx = 0x5ecf10 + esi * 6;
        if ((uint16_t)v == *(uint16_t *)edx) {
            if (sel == 0) {
                return CALL_CDECL(0x402460, (uint32_t)*(uint16_t *)(0x5ecf12 + esi * 6));
            }
            if (sel == 1) {
                return CALL_CDECL(0x402460, (edx & 0xffff0000u) | *(uint16_t *)(0x5ecf14 + esi * 6));
            }
        }
    }

    for (uint32_t esi = 0; esi < 3; esi++) {
        uint32_t edx = 0x5ed048 + esi * 8;
        if ((uint16_t)v == *(uint16_t *)edx) {
            if (sel == 0) {
                return CALL_CDECL(0x402460, (uint32_t)*(uint16_t *)(0x5ed04a + esi * 8));
            }
            if (sel == 1) {
                return CALL_CDECL(0x402460, (v & 0xffff0000u) | *(uint16_t *)(0x5ed04c + esi * 8));
            }
            if (sel == 2) {
                return CALL_CDECL(0x402460, (edx & 0xffff0000u) | *(uint16_t *)(0x5ed04e + esi * 8));
            }
        }
    }

    return v & 0xffff0000u;
}
