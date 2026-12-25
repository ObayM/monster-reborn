#include "../decomp.h"

/* checks a per-team table entry indexed by bit 0 of the object's byte at +2 */
GAME_FN(0x57f970, CDECLCALL, uint32_t, sub_57f970, (uint8_t *obj)) {
    uint32_t idx = obj[2] & 1;
    uint32_t offset = idx * 0xd44u;
    uint16_t value = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, Player_LifePoints) + offset);

    if (value <= 0xbb8)
        return 0;

    value = *(uint16_t *)((uint8_t *)&GAME_VAR(uint8_t, Player_LifePoints) + offset + 6);
    return (value & 0xff00u) != 0;
}
