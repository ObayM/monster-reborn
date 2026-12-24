#include "../decomp.h"

/* checks a flag on a unit and posts one or two packed events depending on random rolls and a table lookup */
GAME_FN(0x5871a0, CDECLCALL, uint32_t, sub_5871a0, (uint8_t *param_1)) {
    if ((param_1[4] & 4) != 0) {
        return (uint32_t)(uintptr_t)param_1 & 0xffff0000u;
    }
    uint32_t outval = 0;
    int32_t r = (int32_t)CALL_CDECL(0x583470, (uint32_t)(uintptr_t)param_1, 0,
                                    (uint32_t)(uintptr_t)&outval);
    if (r == 0) {
        return 0;
    }
    uint32_t b1 = (outval >> 8) & 0xffu;
    uint32_t b0 = outval & 0xffu;
    uint32_t mask = 0;
    int32_t fails = 0;
    for (uint32_t i = 0; i < 3; i++) {
        int32_t rr = (int32_t)CALL_CDECL(0x5bddb0, 2);
        if (rr == 0) {
            fails++;
        } else {
            mask |= 1u << (i & 31);
        }
    }
    uint16_t field = *(uint16_t *)(param_1 + 2);
    uint32_t q = ((uint32_t)field >> 1) & 0x1fu;
    uint32_t arg1a = ((uint32_t)field << 15) | 0xe1u;
    uint64_t ev1 = CALL_CDECL64(0x5b9170, arg1a, 0, mask, q);
    uint32_t edx_left = (uint32_t)(ev1 >> 32);
    if (fails > 1) {
        uint64_t bf = CALL_CDECL64(0x577880, (uint32_t)(uintptr_t)param_1, b0, b1);
        edx_left = (uint32_t)(bf >> 32);
    }
    uint32_t edx_comb = (edx_left & 0xffff0000u) | (uint32_t)field;
    uint32_t idx = q * 0x24u + ((uint32_t)field & 1u) * 0x351u;
    uint32_t val = (&GAME_VAR(uint32_t, 0x00a55d74))[idx];
    if ((val & 0xfffu) == 0) {
        return val & 0xffff0000u;
    }
    uint32_t arg1b = (edx_comb << 15) | 0x94u;
    uint32_t eax2 = CALL_CDECL(0x5b9170, arg1b, q, 0, 0);
    return eax2 & 0xffff0000u;
}
