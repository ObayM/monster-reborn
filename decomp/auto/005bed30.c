#include "../decomp.h"

GAME_FN(0x5bed30, CDECLCALL, void, Record_AddWin, (int32_t param_1)) {
    uint32_t *entry = &((uint32_t *)ADDR(Record_Results))[param_1];
    uint32_t v = *entry;
    if ((v & 0x7ff) < 0x7ff) {
        *entry = ((((v + 1) ^ v) & 0x7ff) ^ v);
    }
}
