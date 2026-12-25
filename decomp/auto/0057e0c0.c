#include "../decomp.h"

/* returns 1, 2 or 3 depending on card type/attribute fields and card id */
GAME_FN(0x57e0c0, CDECLCALL, uint32_t, sub_57e0c0, (uint32_t param_1)) {
    uint32_t t, v, id;
    CALL(Card_Kind, param_1);
    t = CALL(Card_Type, param_1) & 0xffff;
    CALL(Card_Frame, param_1);
    v = CALL(Card_SpellIcon, param_1) & 0xffff;
    if (t == 0x15) {
        return (v == 1) ? 3 : 2;
    }
    if (t == 0x16) {
        return (v == 5) ? 2 : 1;
    }
    id = CALL(Card_Kind, param_1) & 0xffff;
    if ((int32_t)id > 0x5f5) {
        return (id == 0x76d) ? 2 : 1;
    }
    if (id == 0x5f5 || id == 0x39) {
        return 2;
    }
    if ((int32_t)id <= 0x171) {
        return 1;
    }
    if ((int32_t)id <= 0x174) {
        return 2;
    }
    return 1;
}
