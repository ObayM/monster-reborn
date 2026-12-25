#include "../decomp.h"

/* constructs the owned pad list, then registers its cleanup */
GAME_FN(0x548100, CDECLCALL, uint32_t, PadListRef_StaticInit, (void)) {
    CALL(PadListRef_ConstructGlobal);
    return CALL(PadListRef_AtExit);
}
