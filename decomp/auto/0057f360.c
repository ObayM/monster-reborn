#include "../decomp.h"

/* checks a card/attribute combination against several table lookups and global state, returning 1 or 0 */
GAME_FN(0x57f360, CDECLCALL, uint32_t, sub_57f360, (volatile uint16_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t w;
    uint32_t bit0;
    uint32_t sel;
    uint32_t bits;
    uint32_t id;
    uint32_t lookup;
    uint32_t intid;

    (void)param_2;

    w = param_1[1];
    bit0 = w & 1;
    sel = ((w >> 14) & 1) ^ bit0;

    if (param_3 != 0) return 0;
    if ((w & 0x3000) == 0x2000) return 0;

    bits = (w >> 1) & 0x1f;
    if (CALL(Place_CanTribute, sel, bit0, bits) == 0) return 0;
    if (CALL(Player_CanSpecialSummon, sel) == 0) return 0;

    w = param_1[1];
    bit0 = w & 1;
    bits = (w >> 1) & 0x1f;
    if (CALL(Place_CountLinkedKind, bit0, bits, 0x291) == 0) return 0;

    id = CALL(Card_Kind, (uint32_t)param_1[0]) & 0xffff;
    lookup = 0;
    if (id == 0x51) {
        lookup = 0x2e5;
    } else if (id == 0x186) {
        lookup = 0x187;
    }

    intid = CALL(Card_FromKind, lookup) & 0xffff;
    if (CALL(Card_IsProhibited, intid, 0xffffffff) != 0) return 0;
    if (CALL(Deck_CountKind, sel, lookup) == 0) return 0;
    if (CALL(Field_CountFreeZones, sel) != 0) return 1;

    w = param_1[1];
    bit0 = w & 1;
    if (bit0 != sel) return 0;

    bits = (w >> 1) & 0x1f;
    if (CALL(Zone_IsUsable, bit0, bits) != 0) return 1;
    return 0;
}
