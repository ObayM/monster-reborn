#include "../decomp.h"

/* stores a 24-bit value: word at offset 0, then byte at offset 2 */
GAME_FN(0x4f6bb0, THISCALL, void, Pixel24_Store, (void *self, uint32_t value)) {
    FIELD(uint16_t, self, 0) = (uint16_t)value;
    FIELD(uint8_t, self, 2) = (uint8_t)(value >> 16);
}
