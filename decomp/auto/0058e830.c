#include "../decomp.h"

/* checks a flag on the first object and conditionally updates a word field on the second */
GAME_FN(0x58e830, CDECLCALL, uint32_t, sub_58e830, (uint32_t param_1, uint32_t param_2)) {
    uint32_t eax = param_1;

    if ((*(uint8_t *)(eax + 4) & 4) == 0) {
        uint32_t ecx = 0;
        eax = param_2;
        ecx = (*(uint16_t *)(eax + 6) == (uint16_t)ecx) ? 1u : 0u;
        *(uint16_t *)(eax + 6) = (uint16_t)ecx;
    }

    return eax & 0xffff0000u;
}
