#include "../decomp.h"

/* runs one setup step, then tail-calls the next routine */
GAME_FN(0x55dd80, CDECLCALL, uint32_t, sub_55dd80, (void)) {
    CALL(sub_55dd90);
    return CALL(sub_55ddb0);
}
