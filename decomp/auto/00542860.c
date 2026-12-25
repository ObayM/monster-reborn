#include "../decomp.h"

/* tail-calls a method on the global object at 0x5f6d98 */
GAME_FN(0x542860, CDECLCALL, uint32_t, sub_542860, (void)) {
    return CALL(Vector_DestroyAll, (void *)0x5f6d98);
}
