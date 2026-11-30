#include "../decomp.h"

/* returns the global value stored at 0x5f3248 */
GAME_FN(0x447870, CDECLCALL, uint32_t, sub_447870, (void)) {
    return GAME_VAR(uint32_t, 0x5f3248);
}
