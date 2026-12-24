#include "../decomp.h"

/* tail-calls the method at 0x402440 on the global object at 0x5f2410 */
GAME_FN(0x4024d0, CDECLCALL, uint32_t, sub_4024d0, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f2410);
}
