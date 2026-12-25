#include "../decomp.h"

/* returns (value from Edition_Get() + 11) * 100 */
GAME_FN(0x40f2e0, CDECLCALL, int32_t, Edition_GetIdBase, (void)) {
    int32_t v = (int32_t)CALL(Edition_Get);
    return (v + 0xb) * 100;
}
