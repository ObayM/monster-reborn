#include "../decomp.h"

/* looks up a 12-bit value from per-player tables, selected by slot kind (param2) and index (param3) */
GAME_FN(0x570230, CDECLCALL, uint32_t, sub_570230, (uint32_t param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t p = param_1 & 1;
    uint32_t idx = (uint32_t)param_3 + p * 0x351;
    switch (param_2) {
    case 0xb: return ((uint32_t *)0xa56434)[idx] & 0xfff;
    case 0xc: return ((uint32_t *)0xa566b4)[idx] & 0xfff;
    case 0xd: return ((uint32_t *)0xa56574)[idx] & 0xfff;
    case 0xe: return ((uint32_t *)0xa566f0)[idx] & 0xfff;
    case 0xf: return ((uint32_t *)0xa5686c)[idx] & 0xfff;
    }
    int32_t s = (int32_t)(param_2 + (uint32_t)param_3);
    if (s < 0xb) {
        return ((uint32_t *)0xa55d74)[(uint32_t)s * 0x24 + p * 0x351] & 0xfff;
    }
    uint32_t v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
    uint32_t *ptr;
    if (param_1 != (v & 1) || param_2 != ((v >> 8) & 7)) {
        ptr = (uint32_t *)Battle_TargetCard;
    } else {
        ptr = (uint32_t *)Battle_AttackerCard;
    }
    return *ptr & 0xfff;
}
