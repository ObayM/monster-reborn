#include "../decomp.h"

GAME_FN(0x402690, CDECLCALL, uint32_t, Card_IsMonster, (uint32_t value)) {
    uint16_t a = (uint16_t)CALL(Card_Type, value);
    if (a != 0) {
        uint16_t b = (uint16_t)CALL(Card_Type, value);
        if (b < 0x15) {
            return 1;
        }
    }
    return 0;
}
