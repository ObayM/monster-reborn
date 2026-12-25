#include "../decomp.h"

/* checks whether the unit/player at param has the required slot/state flags */
GAME_FN(0x581f40, CDECLCALL, uint32_t, Unit_HasStateFlag, (uint8_t *param)) {
    uint32_t bit = param[2] & 1;
    if (CALL(Field_CountMonstersIf, 1 - bit, 0, 0) == 0) {
        return 0;
    }
    if ((int32_t)CALL(Field_CountActive, bit, 0x22) > 0) {
        return 1;
    }
    if ((int32_t)CALL(Field_CountActive, bit, 0x4ba) > 0) {
        return 1;
    }
    return (int32_t)CALL(Field_CountActive, bit, 0x7f2) > 0;
}
