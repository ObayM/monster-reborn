#include "../decomp.h"

/* wrapper that forwards two arguments plus a zero to the method at ItemList_Add on the global object */
GAME_FN(0x486ca0, CDECLCALL, uint32_t, sub_486ca0, (uint32_t a, uint32_t b)) {
    return CALL(ItemList_Add, GAME_VAR(uint32_t, 0x5f3404), a, b, 0);
}
