#include "../decomp.h"

GAME_FN(0x5bcf60, CDECLCALL, uint32_t, Question_YesNoAbout, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    return CALL(Question_Ask, p1, 0xd, p2, p3);
}
