#include "../decomp.h"

/* 1 if the row is a deck row (only AL is written, upper EAX bits left as they were) */
GAME_FN(0x467900, STDCALL, uint32_t, DeckTable_IsDeckRow, (uint32_t row)) {
    if ((int32_t)row >= 0 && (int32_t)row <= 2) {
        return (row & 0xffffff00u) | 1u;
    }
    return row & 0xffffff00u;
}
