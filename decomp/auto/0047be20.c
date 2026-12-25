#include "../decomp.h"

GAME_FN(0x47be20, THISCALL, uint32_t, JapaneseText_IsNotParsing, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0xc) == 0;
}
