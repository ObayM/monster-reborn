#include "../decomp.h"

/* forwards a two-argument call to FUN_0056da10 with selector 0xb in the middle */
GAME_FN(0x5709f0, CDECLCALL, uint32_t, sub_5709f0, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Field_FindSlotByCardId, param_1, 0xb, param_2);
}
