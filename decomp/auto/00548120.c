#include "../decomp.h"

/* registers the handler at PadListRef_StaticDestruct via the runtime registration routine */
GAME_FN(0x548120, CDECLCALL, uint32_t, PadListRef_AtExit, (void)) {
    return CALL(Exit_Register, AT_PadListRef_StaticDestruct);
}
