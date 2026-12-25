#include "../decomp.h"

/* Tests the selected 16-bit table entry against 3000 using bit 1 of byte 2. */
GAME_FN(0x582330, CDECLCALL, uint32_t, sub_582330, (const uint8_t *param)) {
    uint32_t selector = param[2] & 1u;
    uint32_t index = (0xffffffffu - selector) & 1u;
    uint16_t value = *(const uint16_t *)(uintptr_t)(Player_LifePoints + index * 0xd44u);
    return (uint32_t)(value <= 0x0bb8u);
}
