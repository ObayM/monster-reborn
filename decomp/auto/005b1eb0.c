#include "../decomp.h"

/* compares active slot counts for the side selected by bit 0 of byte offset 2 */
GAME_FN(0x5b1eb0, CDECLCALL, uint32_t, CompareActiveSlots_5b1eb0, (uint8_t *obj)) {
    uint32_t bit = obj[2] & 1;
    uint32_t first = CALL(CountActiveSlots_569d50, 1u - bit);
    uint32_t second = CALL(CountActiveSlots_569d50, bit);
    return (uint32_t)((int32_t)first > (int32_t)second);
}
