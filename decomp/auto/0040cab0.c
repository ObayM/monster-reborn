#include "../types/cursor.h"

/* the card word the selection currently points at */
GAME_FN(0x40cab0, CDECLCALL, uint32_t, Table_GetEntry, (void)) {
    return (uint32_t)(uintptr_t)&SELECTION.cards[SELECTION.picked];
}
