#include "../decomp.h"

/* the first id of this edition's card range: (edition + 11) * 100 */
GAME_FN(0x40f2e0, CDECLCALL, int32_t, Edition_GetIdBase, (void)) {
    return ((int32_t)CALL(Edition_Get) + 11) * 100;
}
