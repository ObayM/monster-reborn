#include "../decomp.h"

/* checks whether the entry at p is valid and its card is currently selected */
GAME_FN(0x5816e0, CDECLCALL, uint32_t, sub_5816e0, (uint8_t *p)) {
    uint32_t t;
    uint32_t id;
    uint32_t r;
    uint32_t sel;

    t = *(uint8_t *)(p + 2) & 1;
    if (CALL(Player_CanSpecialSummon, t) == 0) return 0;

    t = *(uint8_t *)(p + 2) & 1;
    if (CALL(Field_CountFreeZones, t) == 0) return 0;

    id = (uint32_t)*(uint16_t *)p;
    r = CALL(Card_Kind, id, 0);

    t = *(uint8_t *)(p + 2) & 1;
    sel = CALL(Selection_Build, t, r, 0);
    return (int32_t)sel > 0 ? 1u : 0u;
}
