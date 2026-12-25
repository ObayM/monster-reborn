#include "../decomp.h"

GAME_FN(0x402590, CDECLCALL, uint32_t, Card_TypeText, (uint32_t value)) {
    if (value == 0) {
        return ADDR(String_Blank);
    }
    return CALL(Dialog_Text, value + 0x1f4);
}
