#include "../decomp.h"

/* calls two initialization helpers in sequence */
GAME_FN(0x54a3d0, CDECLCALL, uint32_t, sub_54a3d0, (void)) {
    CALL(sub_54a3e0);
    return CALL(sub_54a400);
}
