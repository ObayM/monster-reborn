#include "../decomp.h"

GAME_FN(0x5bcf80, CDECLCALL, uint32_t, Question_Attribute, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t v = (p2 & 0xff) | ((p3 & 0xff) << 8);
    return CALL(Question_Ask, p1, 10u, v, 0u);
}
