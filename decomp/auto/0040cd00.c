#include "../decomp.h"

/* scans a global table for a matching high byte and returns an entry in a parallel array */
GAME_FN(0x40cd00, CDECLCALL, uint32_t, Selection_GetEntryByNumber, (uint32_t param_1)) {
    uint32_t count = GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
    uint32_t index = 0;

    if ((int32_t)count > 0) {
        uint16_t *table = &Selection_Marks;
        do {
            uint16_t entry = table[index];
            if (param_1 == (uint32_t)(entry >> 8))
                break;
            index++;
        } while ((int32_t)index < (int32_t)count);
    }

    return ADDR(Selection_Cards) + index * 4;
}
