#include "../types/duel.h"

GAME_FN(0x4026c0, CDECLCALL, uint32_t, Card_Level, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if (type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 10;
        }
    }
    return (CALL(CardProp_Get, kind) >> 0x19) & 0xf;
}
