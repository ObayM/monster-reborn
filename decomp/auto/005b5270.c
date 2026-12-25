#include "../decomp.h"

/* returns 1 if the active-slot count for the side bit at obj+2 is greater than 1 */
GAME_FN(0x5b5270, CDECLCALL, uint32_t, sub_5b5270, (void *obj)) {
    uint32_t side = FIELD(uint8_t, obj, 2) & 1;
    int32_t count = (int32_t)CALL(CountActiveSlots_569d50, side);
    return (count > 1) ? 1 : 0;
}
