#include "../decomp.h"

/* returns 1 if the two counts from Field_CountSpells sum to at least 2 */
GAME_FN(0x583120, CDECLCALL, uint32_t, sub_583120, (void)) {
    int32_t a = (int32_t)CALL(Field_CountSpells, 1, 0, 0, 1);
    int32_t b = (int32_t)CALL(Field_CountSpells, 0, 0, 0, 1);
    return (uint32_t)((a + b) >= 2);
}
