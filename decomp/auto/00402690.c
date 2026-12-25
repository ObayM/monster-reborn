#include "../decomp.h"

GAME_FN(0x402690, CDECLCALL, uint32_t, Card_IsMonster, (uint32_t kind)) {
    if ((uint16_t)CALL(Card_Type, kind) != 0 && (uint16_t)CALL(Card_Type, kind) < 0x15) {
        return 1;
    }
    return 0;
}
