#include "../decomp.h"

GAME_FN(0x4025b0, CDECLCALL, uint32_t, Card_AttributeText, (uint32_t obj)) {
    if (obj == 0) {
        return 0x5f23d4;
    }
    return CALL(Dialog_Text, obj + 0x212);
}
