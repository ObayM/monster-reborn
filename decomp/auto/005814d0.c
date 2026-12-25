#include "../decomp.h"

/* Checks whether a card's value is below its side's threshold and reads the opposite side's flag. */
GAME_FN(0x5814d0, CDECLCALL, uint32_t, Card_CheckThreshold, (void *card)) {
    uint32_t side = *(uint8_t *)((uint8_t *)card + 2) & 1;
    uint32_t idx = *(uint16_t *)card;
    uint32_t value = CALL(Card_GetValue, side, idx);
    uint16_t threshold = *(uint16_t *)(uintptr_t)(Player_LifePoints + side * 0xd44);

    if ((int32_t)threshold <= (int32_t)value)
        return 0;

    uint32_t other = (1 - side) & 1;
    uint8_t flag = *(uint8_t *)(uintptr_t)(Player_HandCount + other * 0xd44);
    return flag != 0;
}
