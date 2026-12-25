#include "../decomp.h"

/* true when the number of active slots for arg 1 plus arg 0 exceeds one */
GAME_FN(0x5826b0, CDECLCALL, int32_t, HasMultipleActiveSlots_5826b0, (void)) {
    int32_t a = (int32_t)CALL(Field_CountFreeZones, 1u);
    int32_t b = (int32_t)CALL(Field_CountFreeZones, 0u);
    return (a + b) > 1;
}
