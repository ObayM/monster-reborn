#include "../decomp.h"

GAME_FN(0x4025b0, CDECLCALL, uint32_t, Card_AttributeText, (uint32_t value)) {
    if (value == 0) {
        return ADDR(String_Blank);
    }
    return CALL(Dialog_Text, value + 0x212);
}
