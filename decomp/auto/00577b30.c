#include "../decomp.h"

/* Tests whether a bit computed from two indices is set in the mask returned by Field_SendCards */
typedef struct Local_577b30 {
    uint16_t a; /* 0x00 */
    uint16_t b; /* 0x02 */
    uint32_t c; /* 0x04 */
    uint32_t d; /* 0x08 */
    uint32_t e; /* 0x0c */
    uint32_t f; /* 0x10 */
} Local_577b30;
_Static_assert(offsetof(Local_577b30, a) == 0x00 &&
               offsetof(Local_577b30, b) == 0x02 &&
               offsetof(Local_577b30, c) == 0x04 &&
               offsetof(Local_577b30, d) == 0x08 &&
               offsetof(Local_577b30, e) == 0x0c &&
               offsetof(Local_577b30, f) == 0x10, "Local_577b30");

GAME_FN(0x577b30, CDECLCALL, uint32_t, Place_Tribute, (uint32_t param_1, uint32_t param_2)) {
    Local_577b30 local;
    uint32_t mask;
    uint32_t result;

    local.b = (uint16_t)(param_1 & 1);
    mask = 1u << (((param_1 << 4) + param_2) & 31);
    local.c = 0;
    local.d = 0;
    local.e = 0;
    local.a = 0;
    local.f = 0;

    result = CALL(Field_SendCards, (uint32_t)&local, mask, 0xe, 0x1000);
    return (result & mask) != 0;
}
