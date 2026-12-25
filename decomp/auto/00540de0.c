#include "../decomp.h"

/* invokes a two-argument method on the global object at 0x5f6dc0 */
GAME_FN(0x540de0, CDECLCALL, uint32_t, sub_540de0, (void)) {
    return CALL(SharedRef_Init_543d90, (void *)0x5f6dc0, 0, 0);
}
