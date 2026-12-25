#include "../decomp.h"

/* registers the function at SpareTree_StaticDestruct with the CRT exit-time handler list */
GAME_FN(0x545980, CDECLCALL, uint32_t, SpareTree_AtExit, (void)) {
    return CALL(Exit_Register, AT_SpareTree_StaticDestruct);
}
