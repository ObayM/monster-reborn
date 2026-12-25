#include "../decomp.h"

/* Counts active slots on both sides and triggers an update if any exist, unless disabled by flag 0x4 */
GAME_FN(0x58a200, CDECLCALL, uint16_t, sub_58a200, (uint8_t *param)) {
    if ((param[4] & 0x04) != 0) {
        return 0;
    }

    uint32_t count1 = CALL(CountActiveSlots_569d50, (uint32_t)1);
    uint32_t count0 = CALL(CountActiveSlots_569d50, (uint32_t)0);
    uint32_t total = count1 + count0;

    if ((int32_t)total > 0) {
        CALL(sub_5787f0,
                   (uint32_t)(param[2] & 0x01),
                   total * 300u);
    }

    return 0;
}
