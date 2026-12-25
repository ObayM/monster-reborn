#include "../decomp.h"

GAME_FN(0x402560, CDECLCALL, int32_t, Dialog_Text, (int32_t idx)) {
    uint32_t a = CALL(Obj_GetPtr, 0x5f24e8);
    uint32_t b = CALL(Obj_GetPtr, 0x5f24b8);
    return (int32_t)(b + FIELD(uint32_t, a, idx * 4));
}
