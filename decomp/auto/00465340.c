#include "../decomp.h"

/* gives the comparison routine of a sort order (1..8), or leaves *comparer alone for other values */
GAME_FN(0x465340, STDCALL, void, Sort_GetComparer, (uint32_t order, uint32_t *comparer)) {
    switch (order) {
    case 1: *comparer = AT_Compare_CardNumber; break;
    case 2: *comparer = AT_Compare_CardAttackDesc; break;
    case 3: *comparer = AT_Compare_CardDefense; break;
    case 4: *comparer = AT_Compare_CardType; break;
    case 5: *comparer = AT_Compare_CardAttribute; break;
    case 6: *comparer = AT_Compare_CardLevelDesc; break;
    case 7: *comparer = AT_Compare_CardFrame; break;
    case 8: *comparer = AT_Compare_CardSpellIcon; break;
    default: break;
    }
}
