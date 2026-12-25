#include "../decomp.h"

/* static initializer: registers a shutdown/cleanup routine at Global_Release with the C runtime */
GAME_FN(0x540d60, CDECLCALL, uint32_t, sub_540d60, (void)) {
    return CALL(sub_5c387c, (void *)AT_Global_Release);
}
