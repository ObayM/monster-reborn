#include "../decomp.h"

/* picks a message id based on a flag and a card id, then forwards it to sub_402e00 */
GAME_FN(0x4030f0, CDECLCALL, void, sub_4030f0, (uint32_t param_1, uint32_t param_2))
{
    uint32_t edi = 0;
    uint32_t esi = 0;

    if (param_1 == ((uint32_t)(uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c)) & 1)) {
        if (param_2 == 0x420) {
            edi = 0; esi = 0x1000003f;
        } else if (param_2 == 0x3de) {
            edi = 7; esi = 0x1000006c;
        } else if (param_2 == 0x14f) {
            edi = 0; esi = 0x1000003b;
        } else if (param_2 == 0x28a) {
            edi = 2; esi = 0x10000035;
        } else if (param_2 == 0x3c7) {
            edi = 7; esi = 0x10000068;
        } else if (param_2 == 0x3ea) {
            edi = 0; esi = 0x1000003e;
        } else if (param_2 == 0x3f0) {
            edi = 0; esi = 0x1000003d;
        } else if (param_2 == 0x403) {
            edi = 0; esi = 0x1000003c;
        } else if (param_2 == 0x4b4) {
            edi = 7; esi = 0x1000006a;
        } else if (param_2 == 0x438) {
            edi = 2; esi = 0x10000069;
        } else if (param_2 == 0x443) {
            edi = 2; esi = 0x1000006b;
        } else if (param_2 == 0x4b3) {
            edi = 7; esi = 0x10000066;
        } else if (param_2 == 0x4de) {
            edi = 5; esi = 0x1000006d;
        } else if (param_2 == 0x76e) {
            edi = 7; esi = 0x10000067;
        }
    } else {
        uint32_t id = CALL_CDECL(0x402460, param_2);
        uint32_t kind = CALL_CDECL(0x4025d0, id) & 0xffff;
        if (kind == 0x15) {
            uint32_t r;
            edi = 4;
            r = CALL_THIS(0x55c140, (uint32_t *)0x5f25e8);
            esi = (r & 1) + 0x10000052;
        } else if (kind == 0x16) {
            CALL_CDECL(0x402e00, 4, 0x10000057);
            return;
        }
    }
    CALL_CDECL(0x402e00, edi, esi);
}
