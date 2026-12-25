#include "../decomp.h"

/* registers the handler/label at GlobalTree_Cleanup with the runtime routine at 0x5c387c */
GAME_FN(0x48e950, CDECLCALL, uint32_t, sub_48e950, (void)) {
    return CALL(sub_5c387c, AT_GlobalTree_Cleanup);
}
