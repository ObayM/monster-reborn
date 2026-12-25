#include "../decomp.h"

/* Updates packed global state word at CardAnim_State and dword at CardAnim_Arg */
GAME_FN(0x40cd70, CDECLCALL, uint32_t, CardAnim_Start, (uint32_t param_1, uint32_t param_2)) {
    uint32_t eax = (param_1 & 0x7f) << 1;
    uint16_t ecx = CardAnim_State;
    uint32_t edx = param_2;
    uint32_t value;

    ecx &= 0xff01;
    CardAnim_Arg = edx;
    value = eax | ecx;
    CardAnim_State = (uint16_t)value;

    value &= 0xfe;
    value |= 1;
    CardAnim_State = (uint16_t)value;
    return value;
}
