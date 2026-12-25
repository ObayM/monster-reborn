#include "../decomp.h"

/* builds a small query descriptor and returns whether the requested bit is set */
typedef struct BitQueryState BitQueryState;
struct BitQueryState {
    uint16_t f0;   /* 0x00 */
    uint16_t f2;   /* 0x02 */
    uint32_t f4;   /* 0x04 */
    uint32_t f8;   /* 0x08 */
    uint32_t fc;   /* 0x0c */
    uint32_t f10;  /* 0x10 */
};
_Static_assert(
    offsetof(BitQueryState, f0) == 0x00 &&
    offsetof(BitQueryState, f2) == 0x02 &&
    offsetof(BitQueryState, f4) == 0x04 &&
    offsetof(BitQueryState, f8) == 0x08 &&
    offsetof(BitQueryState, fc) == 0x0c &&
    offsetof(BitQueryState, f10) == 0x10 &&
    sizeof(BitQueryState) == 0x14,
    "BitQueryState");

GAME_FN(0x5779d0, CDECLCALL, uint32_t, Place_ReturnToHand,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    BitQueryState local;
    uint32_t mask;
    uint32_t shift;

    local.f4 = 0;
    local.f8 = 0;

    shift = (p1 << 4) + p2;
    mask = 1u << (shift & 31u);

    local.fc = 0;
    local.f0 = (uint16_t)p4;

    local.f2 = (uint16_t)(((uint32_t)(uint8_t)p3 ^ (uint32_t)(uint8_t)p1) & 1u);
    local.f10 = 0;

    uint32_t result = CALL(Field_SendCards, (uint32_t)&local, mask, 0x0b, 0);
    return (result & mask) != 0 ? 1u : 0u;
}
