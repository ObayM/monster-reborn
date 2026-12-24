#include "../decomp.h"

/* tail-calls a method on the global object at 0x5f2fb0 */
GAME_FN(0x40f130, CDECLCALL, uint32_t, sub_40f130, (void)) {
    return CALL_THIS(0x55dcf0, (void *)0x5f2fb0);
}
