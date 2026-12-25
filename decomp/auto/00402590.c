#include "../decomp.h"

GAME_FN(0x402590, CDECLCALL, uint32_t, Card_TypeText, (uint32_t arg)) {
    if (arg == 0) {
        return ADDR(String_Blank);
    }
    return CALL(Dialog_Text, arg + 0x1f4);
}
