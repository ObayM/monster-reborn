#include "../decomp.h"

/* compares the low 16 bits of the values returned by Card_SpellIcon for two pointers to 32-bit values */
GAME_FN(0x465560, CDECLCALL, int32_t, Compare_CardSpellIcon, (uint32_t *param_1, uint32_t *param_2)) {
    uint32_t uVar1 = *param_1;
    uint32_t uVar2 = *param_2;
    uint32_t v2 = CALL(Card_SpellIcon, uVar2);
    uint32_t v1 = CALL(Card_SpellIcon, uVar1);
    return (int32_t)((v1 & 0xffff) - (v2 & 0xffff));
}
