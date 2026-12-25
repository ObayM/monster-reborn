#include "../decomp.h"

/* returns Obj_GetPtr(0x5f24b8) + ((int*)Obj_GetPtr(0x5f24e8))[idx] */
GAME_FN(0x402560, CDECLCALL, int32_t, sub_402560, (int32_t idx)) {
    uint32_t a = CALL(Obj_GetPtr, 0x5f24e8);
    uint32_t b = CALL(Obj_GetPtr, 0x5f24b8);
    return (int32_t)(b + FIELD(uint32_t, a, idx * 4));
}
