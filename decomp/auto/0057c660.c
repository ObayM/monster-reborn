#include "../decomp.h"

GAME_FN(0x57c660, CDECLCALL, uint32_t, Cost_TributeOne, (uint32_t ptr)) {
    uint32_t v = (uint32_t)(*(uint8_t *)(ptr + 2)) & 1;
    CALL(Question_Tribute, v, 0xffff, 1);
    return 1;
}
