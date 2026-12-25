#include "../decomp.h"

/* dispatches a sub-operation by code (param_2) on a record, then runs a post-fixup for codes 11..15 except 14 */
GAME_FN(0x5708d0, CDECLCALL, void, sub_5708d0, (uint32_t a, int32_t op, uint32_t c, uint32_t *rec)) {
    switch (op) {
    case 0xb:
        CALL(sub_56cef0, a, rec);
        break;
    case 0xc:
        CALL(CopyWordAndIncHigh_568d10, a, rec);
        break;
    case 0xd:
        if (c == 0) {
            CALL(Stack_Push, a, rec);
        } else {
            CALL(CopyWordAndAdvance_568ca0, a, rec);
        }
        break;
    case 0xe:
        CALL(Card_AppendEntry, rec);
        break;
    case 0xf:
        CALL(CardRecord_Add, rec, c);
        break;
    default:
        if (op < 5) {
            CALL(sub_568610, a, op, rec, (c >> 8) & 0xff, c & 0xff);
        } else {
            CALL(sub_5686e0, a, op, rec, c & 0xff);
        }
        break;
    }
    if ((((*rec >> 12) & 1) == a) && op != 0xe && op > 10) {
        CALL(sub_56ad50, rec);
    }
}
