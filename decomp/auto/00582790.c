#include "../decomp.h"

/* validates a descriptor and rule-table entry, then returns 2 if the helper lookup succeeds, else 0 */
GAME_FN(0x582790, CDECLCALL, uint32_t, sub_582790_582790, (uint8_t *desc, uint32_t unused, uint32_t third)) {
    uint16_t sel;
    uint16_t kind;
    uint16_t ctrl;
    uint16_t rule;
    uint32_t side;
    uint32_t idx;
    uint32_t tableIndex;

    if (third != 0) return 0;

    sel = FIELD(uint16_t, desc, 0x02);
    kind = (uint16_t)(sel & 0x0fc0);
    if (kind != 0x0200 && kind != 0x01c0) return 0;

    ctrl = FIELD(uint16_t, desc, 0x10);
    side = (uint32_t)((ctrl >> 8) & 1u);
    idx = (uint32_t)((ctrl >> 9) & 0x0fu);

    if ((ctrl & 0x2000u) == 0) return 0;
    if ((ctrl & 0x4000u) != 0) return 0;
    if (side == (uint32_t)(sel & 1u)) return 0;

    tableIndex = side * 0x0d44u + idx * 0x90u;
    if ((FIELD(uint32_t, (void *)0x00a55d74, tableIndex) & 0x0fffu) == 0) return 0;

    rule = FIELD(uint16_t, (void *)0x00a55d7a, tableIndex);
    if ((rule & 1u) == 0) return 0;
    if ((rule & 2u) != 0) return 0;

    return CALL_CDECL(0x56c510, side, idx) != 0 ? 2u : 0u;
}
