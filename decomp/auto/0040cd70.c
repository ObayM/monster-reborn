#include "../decomp.h"

/* Updates packed global state word at 0xa5506a and dword at 0xa5506c */
GAME_FN(0x40cd70, CDECLCALL, uint32_t, sub_40cd70, (uint32_t param_1, uint32_t param_2)) {
    uint32_t eax = (param_1 & 0x7f) << 1;
    uint16_t ecx = GAME_VAR(uint16_t, 0xa5506a);
    uint32_t edx = param_2;
    uint32_t value;

    ecx &= 0xff01;
    GAME_VAR(uint32_t, 0xa5506c) = edx;
    value = eax | ecx;
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)value;

    value &= 0xfe;
    value |= 1;
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)value;
    return value;
}
