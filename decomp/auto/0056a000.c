#include "../decomp.h"

/* counts how many of the 5 slots (0..4) report nonzero from the slot check */
GAME_FN(0x56a000, CDECLCALL, int32_t, CountActiveSlots_56a000, (uint32_t arg)) {
    int32_t count = 0;
    int32_t i = 0;
    do {
        if (CALL_CDECL(0x569f70, arg, i) != 0) {
            count++;
        }
        i++;
    } while (i < 5);
    return count;
}
