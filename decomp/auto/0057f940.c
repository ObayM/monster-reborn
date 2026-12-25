#include "../decomp.h"

/* checks whether the table entry selected by bit 0 of byte param+2 is greater than 2000 */
GAME_FN(0x57f940, CDECLCALL, uint32_t, IsFlagTableValueOver2000_57f940, (const uint8_t *param)) {
    uint32_t bit = *(const uint8_t *)(param + 2) & 1u;
    uint16_t value = (&GAME_VAR(uint16_t, Player_LifePoints))[bit * 1698u];
    return (uint32_t)value > 2000u;
}
