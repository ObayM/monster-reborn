#include "../decomp.h"

/* returns a pointer to a 4-byte-stride table entry indexed by the 16-bit count at 0xa582a2 */
GAME_FN(0x40cab0, CDECLCALL, uint32_t, Table_GetEntry_40cab0, (void)) {
    uint32_t idx = *(uint16_t *)0xa582a2;
    return (uint32_t)(0xa582a4 + idx * 4);
}
