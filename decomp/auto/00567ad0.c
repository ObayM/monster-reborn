#include "../decomp.h"

GAME_FN(0x567ad0, CDECLCALL, uint32_t, Card_IsFusion, (uint32_t value)) {
    uint16_t a = (uint16_t)CALL(Card_Type, value);
    if (a < 0x15) {
        uint16_t b = (uint16_t)CALL(Card_Frame, value);
        if (b == 2) {
            return 1;
        }
    }
    return 0;
}
