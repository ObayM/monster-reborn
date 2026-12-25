#include "../types/duel.h"

GAME_FN(0x4027b0, CDECLCALL, uint32_t, Card_Attack, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if ((int32_t)type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 4000;
        }
    }
    return ((CALL(CardProp_Get, kind) >> 9) & 0x1ff) * 10;
}
