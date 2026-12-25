#include "../decomp.h"

/* runs two initialization helpers in sequence */
GAME_FN(0x45ce30, CDECLCALL, uint32_t, sub_45ce30, (void)) {
    CALL(sub_45ce40);
    return CALL(sub_45ce60);
}
