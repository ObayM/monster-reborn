#include "../decomp.h"

/* stores a value into a global object's field at 0x1314 */
GAME_FN(0x44ba70, CDECLCALL, void, SetGlobalField_44ba70, (uint32_t value)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3280);
    FIELD(uint32_t, base, 0x1314) = value;
}
