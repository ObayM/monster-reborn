#include "../decomp.h"

/* returns true if Field_CountMonstersIf finds more than zero matching slots */
GAME_FN(0x581e80, CDECLCALL, uint32_t, HasSlot_581e80, (uint8_t *param)) {
    int32_t n = (int32_t)CALL(Field_CountMonstersIf, (uint32_t)(param[2] & 1), 1, 0);
    return (uint32_t)(n > 0);
}
