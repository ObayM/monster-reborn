#include "../decomp.h"

/* checks state flags and a card lookup to decide whether the condition holds */
GAME_FN(0x580ec0, CDECLCALL, uint32_t, sub_580ec0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = param_3;
    ecx = param_1;
    if (eax != 0)
        return 0;

    eax = (eax & 0xffff0000u) | (uint32_t)*(uint16_t *)(param_1 + 2u);
    eax = (eax >> 6) & 0x3fu;
    if ((int32_t)eax < 0x20 || (int32_t)eax > 0x22)
        goto check_param2;

    eax = (uint32_t)*(uint16_t *)(param_1 + 0x10u);
    ecx = (eax >> 8) & 1u;
    eax = (eax >> 9) & 0xfu;
    eax *= 144u;
    edx = ecx * 849u;
    if ((*(uint32_t *)(0xa55d74u + eax + edx * 4u) & 0xfffu) != 0)
        return 1;

check_param2:
    esi = param_2;
    if (esi == 0)
        return 0;

    /* mov cx preserves the upper half of ecx, which differs by incoming path */
    ecx = (ecx & 0xffff0000u) | (uint32_t)*(uint16_t *)esi;
    eax = CALL_CDECL(0x4025d0, ecx);
    if ((uint16_t)eax < 0x15u)
        return 0;

    eax = (eax & 0xffff0000u) | (uint32_t)*(uint16_t *)(esi + 2u);
    if (((uint8_t)eax & 0x3eu) > 0x14u)
        return 0;
    if ((eax & 0x3000u) != 0)
        return 0;

    /* only the low 16 bits are replaced; the upper half still comes from the first call */
    eax = (eax & 0xffff0000u) | (uint32_t)*(uint16_t *)esi;
    eax = CALL_CDECL(0x4022e0, eax);
    return ((uint16_t)eax != 0x603u) ? 1u : 0u;
}
