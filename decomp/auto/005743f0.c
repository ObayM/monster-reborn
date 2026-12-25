#include "../decomp.h"

/* gives the monster to the player who should have it, or destroys it when there's no room */
GAME_FN(0x5743f0, CDECLCALL, uint32_t, Monster_SettleController, (uint32_t p1, int32_t p2)) {
    uint32_t a = p1 & 1;
    uint32_t flags = FIELD(uint32_t, ADDR(Place_Card), ((uint32_t)p2 * 0x24 + a * 0x351) * 4);
    if ((flags & 0xfff) == 0) {
        return 0;
    }
    uint32_t r = CALL(Monster_GetController, p1, p2);
    if (r == p1) {
        return 0;
    }
    uint32_t idx = CALL(Field_FindFreeZone, r);
    if (idx == 0xffffffffu) {
        CALL(Place_Destroy, p1, p2, 1, 0);
        return 1;
    }
    uint32_t a2 = (((uint32_t)p2 & 0xff) << 8) | (p1 & 0xff);
    uint32_t a3 = ((idx & 0xff) << 8) | (r & 0xff);
    CALL(Place_MoveTo, p1, a2, a3);
    return 1;
}
