#include "../decomp.h"

/* std::map-style iterator increment (in-order successor); self->node is the current tree node */
GAME_FN(0x496460, THISCALL, uint32_t, ComMap_NextNode, (uint32_t *self)) {
    uint32_t guardA, guardB;
    uint32_t esi;
    uint32_t eax;

    CALL(CritSec_Enter, &guardB);
    esi = FIELD(uint32_t, *self, 8);
    if (esi == ComMap_Nil) {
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
        if (eax != ComMap_Nil) {
            do {
                esi = eax;
                eax = *(uint32_t *)esi;
            } while (eax != ComMap_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, &guardA);
        *self = esi;
    }
    return CALL_THIS(AT_CritSec_Leave, &guardB);
}
