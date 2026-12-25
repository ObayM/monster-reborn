#include "../decomp.h"

/* stores a value into a global object's field at 0x1314 */
GAME_FN(0x44ba70, CDECLCALL, void, DuelField_SetDrawMask, (uint32_t value)) {
    uint32_t base = (uint32_t)DuelField_Instance;
    FIELD(uint32_t, base, 0x1314) = value;
}
