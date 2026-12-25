#include "../decomp.h"

GAME_FN(0x402590, CDECLCALL, uint32_t, Card_TypeText, (uint32_t arg)) {
    if (arg == 0) {
        return 0x5f23d4;
    }
    return CALL(Dialog_Text, arg + 0x1f4);
}
