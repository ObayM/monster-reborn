#include "../decomp.h"

typedef struct BitQuery {
    uint16_t f0;  /* 0x00 */
    uint16_t f2;  /* 0x02 */
    uint32_t f4;  /* 0x04 */
    uint32_t f8;  /* 0x08 */
    uint32_t fc;  /* 0x0c */
    uint32_t f10; /* 0x10 */
} BitQuery;
_Static_assert(sizeof(BitQuery) == 0x14 &&
               offsetof(BitQuery, f0) == 0x00 && offsetof(BitQuery, f2) == 0x02 &&
               offsetof(BitQuery, f4) == 0x04 && offsetof(BitQuery, f8) == 0x08 &&
               offsetof(BitQuery, fc) == 0x0c && offsetof(BitQuery, f10) == 0x10,
               "BitQuery");

/* queries a per-(row,column) bit through a helper taking a small state struct */
GAME_FN(0x577bf0, CDECLCALL, uint32_t, sub_577bf0_577bf0, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    BitQuery st;
    uint32_t bit = 1u << (((a1 << 4) + a2) & 31);
    uint32_t res;

    st.f4 = 0;
    st.f8 = 0;
    st.fc = 0;
    st.f0 = (uint16_t)a4;
    st.f2 = (uint16_t)((a3 ^ a1) & 1);
    st.f10 = 0;

    res = CALL_CDECL(0x576960, (uint32_t)&st, bit, 0xe, 0);
    return ((res & bit) != 0) ? 1u : 0u;
}
