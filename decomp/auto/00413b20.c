#include "../decomp.h"

/* sets a field of a global object to 3 */
GAME_FN(0x413b20, CDECLCALL, void, AttackDisplay_AwaitTarget, (void)) {
    FIELD(uint32_t, (uint32_t)AttackDisplay_Instance, 0x10) = 3;
}
