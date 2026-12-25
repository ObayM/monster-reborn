#include "../decomp.h"

/* calls PadListRef_ConstructGlobal, then tail-calls PadListRef_AtExit and returns its result */
GAME_FN(0x548100, CDECLCALL, uint32_t, PadListRef_StaticInit, (void)) {
    CALL(PadListRef_ConstructGlobal);
    return CALL(PadListRef_AtExit);
}
