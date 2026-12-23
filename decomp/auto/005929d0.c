#include "../decomp.h"

/* if a global index is in [0, 0xc), invoke game callback with 9 */
GAME_FN(0x5929d0, CDECLCALL, void, sub_5929d0, (void)) {
    int32_t v = GAME_VAR(int32_t, 0xa55048);
    if (v >= 0 && v < 0xc) {
        CALL_CDECL(0x45e240, 9);
    }
}
