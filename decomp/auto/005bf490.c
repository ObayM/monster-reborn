#include "../decomp.h"

GAME_FN(0x5bf490, CDECLCALL, void, Pointer_ShowAction, (int param_1))
{
    uint32_t obj = Pointer_Object;
    *(uint32_t *)(obj + 0x108) = param_1 + 1;
    *(uint8_t *)(obj + 0x10c) = 1;
}
