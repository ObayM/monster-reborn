#include "../decomp.h"

/* runs one setup step, then tail-calls the next routine */
GAME_FN(0x55dd80, CDECLCALL, uint32_t, sub_55dd80, (void)) {
    CALL_CDECL(0x55dd90);
    return CALL_CDECL(0x55ddb0);
}
