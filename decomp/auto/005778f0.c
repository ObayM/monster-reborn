#include "../decomp.h"

/* Builds a 20-byte local descriptor and tests the bit returned by Field_SendCards. */
typedef struct BitQueryState {
    uint16_t word0;   /* 0x00 */
    uint16_t word2;   /* 0x02 */
    uint32_t dword4;  /* 0x04 */
    uint32_t dword8;  /* 0x08 */
    uint32_t dwordc;  /* 0x0c */
    uint32_t dword10; /* 0x10 */
} BitQueryState;
_Static_assert(offsetof(BitQueryState, word0) == 0x00 &&
               offsetof(BitQueryState, word2) == 0x02 &&
               offsetof(BitQueryState, dword4) == 0x04 &&
               offsetof(BitQueryState, dword8) == 0x08 &&
               offsetof(BitQueryState, dwordc) == 0x0c &&
               offsetof(BitQueryState, dword10) == 0x10, "BitQueryState");

GAME_FN(0x5778f0, CDECLCALL, uint32_t, Place_Banish, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    BitQueryState state;
    uint32_t mask;
    uint32_t result;

    mask = 1u << (((param_1 << 4) + param_2) & 31u);

    state.word2 = (uint16_t)(param_1 & 1u);
    state.dword4 = 0;
    state.dword8 = 0;
    state.dwordc = 0;
    state.word0 = 0;
    state.dword10 = 0;

    result = CALL(Field_SendCards, (uint16_t *)&state, mask, 0xf, param_3);
    return ((result & mask) != 0);
}
