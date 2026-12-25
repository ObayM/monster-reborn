#include "../decomp.h"

/* scans a per-byte table and calls Place_RemoveLink for entries matching param_2 */
GAME_FN(0x56aca0, CDECLCALL, uint32_t, sub_56aca0, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t esi = param_1 & 0xffu;
    uint32_t edi = (param_1 >> 8) & 0xffu;
    uint32_t bit = param_1 & 1u;

    uint32_t ecx = bit + bit * 2u;
    uint32_t edx = ecx + ecx * 8u;
    edx <<= 1;
    edx -= bit;
    edx <<= 4;
    edx += bit;

    uint32_t eax = edi + edi * 8u;
    eax <<= 4;
    edx = eax + edx * 4u;

    uint32_t offset = edx;
    uint32_t eax_state = eax;

    if (GAME_VAR(uint16_t, Place_LinkCount + offset) == 0) {
        return eax_state;
    }

    uint32_t ebx = 0;

    for (;;) {
        uint8_t al = GAME_VAR(uint8_t, Place_LinkKind + offset + ebx * 2u) & 0x0fu;
        uint16_t cx = GAME_VAR(uint16_t, Place_LinkFrom + offset + ebx * 2u);

        eax_state = (eax_state & 0xffffff00u) | (uint32_t)al;

        if (al == 3 || (al > 10 && al <= 13)) {
            eax_state = (uint32_t)cx;
            uint32_t masked = eax_state & 0xe000u;
            eax_state = masked;

            if (masked != 0) {
                ecx = masked;
            } else {
                ecx = (uint32_t)cx;
            }

            if ((uint16_t)ecx == (uint16_t)param_2) {
                CALL(Place_RemoveLink, esi, edi, ebx);
                eax_state = (uint32_t)param_3;

                if (param_3 == 0) {
                    return eax_state;
                }
                goto bottom_check;
            }
        }

        ebx++;
        ebx &= 0xffffffffu;

    bottom_check:
        {
            uint16_t curcount = GAME_VAR(uint16_t, Place_LinkCount + offset);
            if ((int32_t)ebx < (int32_t)(uint32_t)curcount) {
                continue;
            }
            return eax_state;
        }
    }
}
