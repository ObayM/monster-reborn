#include "../decomp.h"

/* copies count 0x10-byte shared-ref elements from val and returns the last call's result */
GAME_FN(0x422340, STDCALL, uint32_t, Vector_FillLanGames, (uint8_t *first, uint32_t count, uint8_t *val)) {
    uint32_t ret = 0;
    while (count != 0) {
        ret = CALL(SharedRef_CopyLanGame, first, val);
        first += 0x10;
        --count;
    }
    return ret;
}
