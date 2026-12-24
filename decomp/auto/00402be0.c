#include "../decomp.h"

/* card-id event dispatcher: selects an event code and forwards it to sub_402e00 */
GAME_FN(0x402be0, CDECLCALL, uint32_t, sub_402be0_402be0, (uint32_t param_1, int32_t param_2)) {
    uint32_t a = 0;
    uint32_t b = 0;
    if (param_1 == ((~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1)) {
        if (param_2 == 0x3f0 || param_2 == 0x447 || param_2 == 0x487) {
            b = 0x10000043 + (CALL_THIS(0x55c140, (uint32_t *)0x5f25e8) & 1);
        } else if (param_2 == 0x420) {
            a = 5;
            b = 0x10000037;
        } else if (param_2 != 0x28a && param_2 != 0x3c7 && param_2 != 0x3de &&
                   param_2 != 0x438 && param_2 != 0x443 && param_2 != 0x4b3 &&
                   param_2 != 0x4b4 && param_2 != 0x4de && param_2 != 0x76e) {
            uint32_t id = CALL_CDECL(0x402460, (uint32_t)param_2);
            uint32_t bits = CALL_CDECL(0x4025d0, id) & 0xffff;
            if (bits == 0x15) {
                uint8_t f = GAME_VAR(uint8_t, 0xa577fa);
                uint32_t one = (((f & 1) != param_1) && ((f & 0xe) == 6)) ? 1 : 0;
                uint32_t mod = one * 3 + 3;
                uint32_t rem = 0;
                if (mod != 0) {
                    rem = CALL_THIS(0x55c140, (uint32_t *)0x5f25e8) % mod;
                    if (rem > 5) rem = 0xffffffff;
                }
                if (rem <= 5) {
                    switch (rem) {
                    case 0: a = 2; b = 0x10000033; break;
                    case 1: a = 0; b = 0x10000036; break;
                    case 2: a = 2; b = 0x10000038; break;
                    case 3: a = 1; b = 0x10000034; break;
                    case 4: a = 5; b = 0x10000037; break;
                    default: a = 10; b = 0x10000039; break;
                    }
                }
            } else if (bits == 0x16) {
                uint32_t id2 = CALL_CDECL(0x402460, (uint32_t)param_2);
                uint32_t r = CALL_CDECL(0x402700, id2);
                a = 7;
                b = ((uint16_t)r == 2) ? 0x10000051 : 0x1000003a;
            }
        }
    }
    return CALL_CDECL(0x402e00, a, b);
}
