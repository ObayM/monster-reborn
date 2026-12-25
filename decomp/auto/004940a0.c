#include "../decomp.h"

/* one-time initialization guard for the global object at 0x5f3490 */
GAME_FN(0x4940a0, CDECLCALL, void, InitOnce_4940a0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0x5f3488);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0x5f3488) = (uint8_t)(flag | 1);
        CALL(Buffer_Free_45b9f0, (void *)0x5f3490);
    }
}
