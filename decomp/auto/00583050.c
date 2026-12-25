#include "../decomp.h"

/* checks packet/command flags and validates the resulting indices */
GAME_FN(0x583050, CDECLCALL, uint32_t, sub_583050, (uint32_t param_1)) {
    uint16_t flags = *(uint16_t *)(param_1 + 2);
    int32_t result;

    if ((flags & 0x3000) != 0x2000) {
        return 0;
    }

    result = (int32_t)CALL(Field_FindFreeSpellZone, (uint32_t)(flags & 1));
    if (result < 0) {
        return 0;
    }

    result = (int32_t)CALL(Grave_FindCopy,
        (uint32_t)(*(uint8_t *)(param_1 + 2) & 1),
        (int32_t)((*(uint16_t *)(param_1 + 4) & 0x1fe0) >> 5)
    );
    return result >= 0;
}
