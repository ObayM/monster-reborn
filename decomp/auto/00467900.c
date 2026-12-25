#include "../decomp.h"

/* returns 1 if the argument is in range 0..2, else 0 (only AL is written, upper EAX bits left as arg) */
GAME_FN(0x467900, STDCALL, uint32_t, DeckTable_IsDeckRow, (uint32_t param_1)) {
    int32_t v = (int32_t)param_1;
    if (v >= 0 && v <= 2) {
        return (param_1 & 0xffffff00u) | 1u;
    }
    return param_1 & 0xffffff00u;
}
