#include "../decomp.h"

/* maps a type id (1..8) to the address of a handler routine, written to *out; other ids leave *out untouched */
GAME_FN(0x465340, STDCALL, void, Sort_GetComparer, (uint32_t id, uint32_t *out)) {
    switch (id) {
    case 1: *out = AT_Compare_CardNumber; break;
    case 2: *out = AT_Compare_CardAttackDesc; break;
    case 3: *out = AT_Compare_CardDefense; break;
    case 4: *out = AT_Compare_CardType; break;
    case 5: *out = AT_Compare_CardAttribute; break;
    case 6: *out = AT_Compare_CardLevelDesc; break;
    case 7: *out = AT_Compare_CardFrame; break;
    case 8: *out = AT_Compare_CardSpellIcon; break;
    default: break;
    }
}
