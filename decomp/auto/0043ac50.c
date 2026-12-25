#include "../decomp.h"

/* clears the flag byte at +4 on each non-NULL pointer in the 5-entry array at this+0x15c */
GAME_FN(0x43ac50, THISCALL, void, DuelList_HideSlots, (uint8_t *self)) {
    uint8_t *p = self + 0x15c;
    int i = 5;
    do {
        uint8_t *target = *(uint8_t **)p;
        if (target != NULL) {
            target[4] = 0;
        }
        p += 0x10;
        i--;
    } while (i != 0);
}
