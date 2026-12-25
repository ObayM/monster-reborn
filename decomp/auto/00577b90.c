#include "../decomp.h"

/* Builds a 20-byte probe state for a bit index and checks the resulting bit */
typedef struct BitProbeState BitProbeState;
struct BitProbeState {
    uint16_t w0; /* 0x00 */
    uint16_t w1; /* 0x02 */
    uint32_t d1; /* 0x04 */
    uint32_t d2; /* 0x08 */
    uint32_t d3; /* 0x0c */
    uint32_t d4; /* 0x10 */
};
_Static_assert(offsetof(BitProbeState, w0) == 0x00 && offsetof(BitProbeState, w1) == 0x02 &&
               offsetof(BitProbeState, d1) == 0x04 && offsetof(BitProbeState, d2) == 0x08 &&
               offsetof(BitProbeState, d3) == 0x0c && offsetof(BitProbeState, d4) == 0x10 &&
               sizeof(BitProbeState) == 0x14, "BitProbeState");

/* a fusion material goes to the graveyard */
GAME_FN(0x577b90, CDECLCALL, uint32_t, Place_UseAsMaterial, (uint32_t param_1, uint32_t param_2)) {
    BitProbeState st;
    uint32_t idx;
    uint32_t mask;
    uint32_t r;

    idx = (param_1 << 4) + param_2;
    st.w1 = (uint16_t)(param_1 & 1);
    mask = 1u << (idx & 31);
    st.w0 = 0;
    st.d1 = 0;
    st.d2 = 0;
    st.d3 = 0;
    st.d4 = 0;
    r = CALL(Field_SendCards, &st, mask, 0xe, 0x20);
    return ((r & mask) != 0) ? 1u : 0u;
}
