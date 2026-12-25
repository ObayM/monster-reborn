#include "../decomp.h"

GAME_FN(0x588640, CDECLCALL, uint16_t, Run_TwoProngedAttack, (uint8_t *base)) {
    uint8_t *p = base;
    uint16_t flags = *(uint16_t *)(p + 4);
    if ((flags & 4) != 0 || (flags & 0xe000) != 0x6000)
        return 0;

    uint32_t mask = 0;
    if ((flags & 0xe000) != 0) {
        int32_t i = 0;
        do {
            if (CALL(Effect_TargetIsThere, p, i, &base) == 0)   /* the argument's slot gets the result */
                return 0;
            uint32_t v = (uint32_t)base;
            uint32_t sh = ((v >> 8) & 0xff) + (v << 4);
            mask |= 1u << (sh & 31);
            i++;
        } while (i < (int32_t)((uint32_t)(*(volatile uint16_t *)(p + 4)) >> 13));
    }

    CALL(Field_DestroyBy, (uint32_t)p, mask);
    return 0;
}
