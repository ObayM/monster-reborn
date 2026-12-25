#include "../decomp.h"

typedef struct Buf57e2b0 {
    uint16_t f00; /* 0x00 */
    uint16_t f02; /* 0x02 */
    uint16_t f04; /* 0x04 */
    uint16_t f06; /* 0x06 */
    uint16_t f08; /* 0x08 */
    uint16_t f0a; /* 0x0a */
    uint16_t f0c; /* 0x0c */
    uint16_t f0e; /* 0x0e */
    uint16_t f10; /* 0x10 */
    uint16_t f12; /* 0x12 */
} Buf57e2b0;
_Static_assert(offsetof(Buf57e2b0, f00) == 0x00 &&
               offsetof(Buf57e2b0, f02) == 0x02 &&
               offsetof(Buf57e2b0, f04) == 0x04 &&
               offsetof(Buf57e2b0, f06) == 0x06 &&
               offsetof(Buf57e2b0, f08) == 0x08 &&
               offsetof(Buf57e2b0, f0a) == 0x0a &&
               offsetof(Buf57e2b0, f0c) == 0x0c &&
               offsetof(Buf57e2b0, f0e) == 0x0e &&
               offsetof(Buf57e2b0, f10) == 0x10 &&
               offsetof(Buf57e2b0, f12) == 0x12 &&
               sizeof(Buf57e2b0) == 20, "Buf57e2b0");

GAME_FN(0x57e2b0, CDECLCALL, uint32_t, Chain_CanUseAt,
        (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4))
{
    Buf57e2b0 st;
    uint32_t idx = param4 * 0x90u + (param3 & 1u) * 0xd44u;
    const uint8_t *tbl = (const uint8_t *)(uint32_t)(ADDR(Place_Card) + idx);

    uint16_t w0 = *(const uint16_t *)tbl;
    uint32_t ne = (param2 != param3) ? 1u : 0u;
    uint32_t x = ((ne << 13) | (param4 & 0x1fu)) << 1;
    x |= (param3 & 1u);

    uint16_t ax = (uint16_t)x;
    uint16_t dx = *(const uint16_t *)(param1 + 2u);
    dx ^= ax;
    dx &= 0xfc0u;
    ax ^= dx;

    uint32_t v = *(const uint32_t *)tbl;
    uint32_t eax = ((v >> 12) & 1u) + (((v >> 24) & 0x7fu) * 2u);
    eax <<= 5;
    eax &= 0x1fe0u;

    st.f00 = (uint16_t)(w0 & 0xfffu);
    st.f02 = ax;
    st.f04 = (uint16_t)eax;
    st.f06 = 0;
    st.f08 = 0;
    st.f0a = 0;
    st.f0c = 0;
    st.f0e = 0;
    st.f10 = *(const uint16_t *)(param1 + 0x10u);
    st.f12 = *(const uint16_t *)(param1 + 0x12u);

    if (*(const uint8_t *)(tbl + 6) & 2u) {
        return CALL(Effect_CanUseFaceUp, (uint32_t)&st, param1);
    }
    return CALL(Effect_CanUseSet, (uint32_t)&st, param1);
}
