#include "../decomp.h"

/* std::map-style iterator increment (in-order successor); self->node is the current tree node */
GAME_FN(0x496460, THISCALL, uint32_t, MapIter_Inc_496460, (uint32_t *self)) {
    uint32_t guardA, guardB;
    uint32_t esi;
    uint32_t eax;

    CALL(CritSec_Enter, &guardB);
    esi = FIELD(uint32_t, *self, 8);
    if (esi == GAME_VAR(uint32_t, 0x5f3514)) {
        eax = FIELD(uint32_t, *self, 4);
        if (*self == FIELD(uint32_t, eax, 8)) {
            do {
                *self = eax;
                eax = FIELD(uint32_t, eax, 4);
            } while (*self == FIELD(uint32_t, eax, 8));
        }
        if (FIELD(uint32_t, *self, 8) != eax) {
            *self = eax;
        }
    } else {
        CALL(CritSec_Enter, &guardA);
        eax = *(uint32_t *)esi;
        if (eax != GAME_VAR(uint32_t, 0x5f3514)) {
            do {
                esi = eax;
                eax = *(uint32_t *)esi;
            } while (eax != GAME_VAR(uint32_t, 0x5f3514));
        }
        CALL_THIS(AT_sub_5c1ec9, &guardA);
        *self = esi;
    }
    return CALL_THIS(AT_sub_5c1ec9, &guardB);
}
