#include "../decomp.h"

/* calls two helpers in sequence and returns the second helper's result */
GAME_FN(0x48e920, CDECLCALL, uint32_t, sub_48e920, (void)) {
    CALL(sub_48e930);
    return CALL(sub_48e950);
}
