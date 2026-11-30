#include "../decomp.h"

/* stores param+1 into a global object field and flags it */
GAME_FN(0x5bf490, CDECLCALL, void, sub_5bf490, (int param_1))
{
    uint32_t obj = GAME_VAR(uint32_t, 0x5f33e4);
    *(uint32_t *)(obj + 0x108) = param_1 + 1;
    *(uint8_t *)(obj + 0x10c) = 1;
}
