#include "../decomp.h"

/* updates a packed 16-bit entry indexed by a signed index below 0x80 */
GAME_FN(0x40cc60, CDECLCALL, int32_t, sub_40cc60, (int32_t index, uint32_t value)) {
    if (index < 0x80) {
        uint8_t *base = (uint8_t *)&GAME_VAR(uint16_t, 0xa584a4);
        uint16_t *entry = (uint16_t *)(base + (uint32_t)index * 2u);
        uint32_t packed = (*(uint8_t *)entry & 0x1fu) + (value << 8);
        *entry = (uint16_t)packed;
    }
    return index;
}
