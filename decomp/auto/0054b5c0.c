#include "../decomp.h"

/* updates byte at offset 0x10 and notifies Flag_Set if it changed */
GAME_FN(0x54b5c0, THISCALL, void, sub_54b5c0, (void *self, uint32_t val)) {
    if (FIELD(uint8_t, self, 0x10) != (uint8_t)val) {
        FIELD(uint8_t, self, 0x10) = (uint8_t)val;
        CALL(Flag_Set, self, (uint8_t)val == 0);
    }
}
