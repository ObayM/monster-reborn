#include "../decomp.h"

/* sets ECX to the fixed object at 0x5f23d8 and tail-calls 0x402440 */
GAME_FN(0x402530, CDECLCALL, uint32_t, sub_402530, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f23d8);
}
