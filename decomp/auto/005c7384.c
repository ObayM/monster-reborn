#include "../decomp.h"

/* forwards two size arguments (0x10000, 0x30000) to another allocator/initializer */
GAME_FN(0x5c7384, CDECLCALL, uint32_t, Float_SetDefaultPrecision, (void)) {
    return CALL(FloatControl_Set, 0x10000, 0x30000);
}
