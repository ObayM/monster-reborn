#include "../decomp.h"

typedef struct UnitSel_57bb20 {
    uint16_t id;    /* 0x00 */
    uint8_t flags;  /* 0x02 */
} UnitSel_57bb20;
_Static_assert(offsetof(UnitSel_57bb20, id) == 0 && offsetof(UnitSel_57bb20, flags) == 2, "UnitSel_57bb20");

/* validates a side/index pair against a global placement table and the selection's flags */
GAME_FN(0x57bb20, CDECLCALL, uint32_t, UnitSel_Check, (UnitSel_57bb20 *sel, uint32_t param)) {
    uint32_t side = param & 0xffu;
    uint32_t idx = (param >> 8) & 0xffu;
    uint32_t parity = param & 1u;
    uint8_t *entry = (uint8_t *)Place_Card + idx * 0x90u + parity * 0xd44u;
    uint16_t word = *(uint16_t *)entry;
    uint32_t low12 = word & 0xfffu;
    uint32_t flagBit;

    if (CALL(Place_CanBeTargeted, side, idx) == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, (uint32_t)sel->id) == 0x16) {
        if (CALL(Monster_IgnoresSpells, side, idx) != 0)
            return 0;
    }
    flagBit = sel->flags & 1u;
    if (side != flagBit)
        return 0;
    if (idx >= 5)
        return 0;
    if (low12 == 0)
        return 0;
    return (((*(uint32_t *)entry >> 12) & 1u) == flagBit) ? 1u : 0u;
}
