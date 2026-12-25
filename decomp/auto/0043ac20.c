#include "../decomp.h"

/* marks five embedded entries active and forwards to a cleanup routine */
GAME_FN(0x43ac20, THISCALL, uint32_t, DuelList_ShowSlots, (uint8_t *self)) {
    uint8_t *entry = self + 0x15c;
    int i;

    for (i = 0; i < 5; i++, entry += 0x10) {
        uint32_t p = FIELD(uint32_t, entry, 0);
        if (p != 0) {
            FIELD(uint8_t, (uint8_t *)p, 4) = 1;
        }
    }
    return CALL(DuelList_PointAtSlot, self, FIELD(uint32_t, self, 0x1b8));
}
