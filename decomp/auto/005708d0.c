#include "../decomp.h"

GAME_FN(0x5708d0, CDECLCALL, void, Card_PutAt, (uint32_t a, int32_t op, uint32_t c, uint32_t *rec)) {
    switch (op) {
    case 0xb:
        CALL(Hand_AddCard, a, rec);
        break;
    case 0xc:
        CALL(Fusion_AddCard, a, rec);
        break;
    case 0xd:
        if (c == 0) {
            CALL(Deck_AddOnTop, a, rec);
        } else {
            CALL(Deck_AddAtBottom, a, rec);
        }
        break;
    case 0xe:
        CALL(Grave_AddCard, rec);
        break;
    case 0xf:
        CALL(Banished_AddCard, rec, c);
        break;
    default:
        if (op < 5) {
            CALL(Place_PutMonster, a, op, rec, (c >> 8) & 0xff, c & 0xff);
        } else {
            CALL(Place_PutSpell, a, op, rec, c & 0xff);
        }
        break;
    }
    if ((((*rec >> 12) & 1) == a) && op != 0xe && op > 10) {
        CALL(Prohibition_ForgetCard, rec);
    }
}
