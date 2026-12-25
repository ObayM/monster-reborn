#include "../decomp.h"

/* returns a pointer to a 4-byte-stride table entry indexed by the 16-bit count at Selection_Picked */
GAME_FN(0x40cab0, CDECLCALL, uint32_t, Table_GetEntry, (void)) {
    uint32_t idx = *(uint16_t *)ADDR(Selection_Picked);
    return (uint32_t)(ADDR(Selection_Cards) + idx * 4);
}
