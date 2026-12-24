#include "../decomp.h"

/* construct array of 2 objects at 0x5f3260 */
GAME_FN(0x44b8f0, CDECLCALL, uint32_t, sub_44b8f0, (void)) {
    return CALL_STD(0x5c3e67, 0x5f3260, 0x10, 2, 0x4597b0, 0x55dc70);
}
