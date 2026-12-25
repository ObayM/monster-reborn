#include "../decomp.h"

/* scans two boards of 11 slots; returns 1 if any occupied slot has no matching piece */
GAME_FN(0x5813d0, CDECLCALL, uint32_t, sub_5813d0, (uint16_t *param_1, uint32_t param_2, int32_t param_3)) {
    uint32_t target = (param_3 == 0) ? 0 : (uint32_t)(*param_1);
    uint32_t side = *(uint8_t *)((uint8_t *)param_1 + 2) & 1;
    int ebp, edi, eax;
    uint32_t *p;

    if (CALL(Hand_HasEnough, side, 5, target, 0, 0) == 0)
        return 0;

    for (ebp = 0; ebp < 2; ebp++) {
        p = &GAME_VAR(uint32_t, Place_Card) + (ebp & 1) * 0x351;
        for (edi = 0; edi <= 4; edi++) {
            if ((*p & 0xfff) != 0 && CALL(Monster_IgnoresSpells, ebp, edi) == 0)
                return 1;
            p += 0x24;
        }
        for (eax = 5; eax <= 10; eax++) {
            if ((*p & 0xfff) != 0)
                return 1;
            p += 0x24;
        }
    }
    return 0;
}
