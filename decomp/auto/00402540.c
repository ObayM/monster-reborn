#include "../decomp.h"

/* indexes a 16-bit table inside the object returned by Obj_GetPtr */
GAME_FN(0x402540, CDECLCALL, uint16_t, GetWord_402540, (int index)) {
    uint32_t base = CALL(Obj_GetPtr, (uint32_t *)0x5f2518);
    return *(uint16_t *)(base + index * 2);
}
