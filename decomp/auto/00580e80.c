#include "../decomp.h"

/* checks whether the required slot counts are available on both sides */
GAME_FN(0x580e80, CDECLCALL, uint32_t, CheckSlotAvailability_580e80, (uint32_t obj)) {
    uint32_t side = (*(uint8_t *)(obj + 2)) & 1;
    if (CALL(CountActiveSlots_569d50, 1 - side) == 0)
        return 0;
    side = (*(uint8_t *)(obj + 2)) & 1;
    return CALL(CountActiveSlots_56a000, side) != 0;
}
