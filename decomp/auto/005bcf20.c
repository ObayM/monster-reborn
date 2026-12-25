#include "../decomp.h"

GAME_FN(0x5bcf20, CDECLCALL, uint32_t, Question_ViewOpponentsDeck, (uint32_t p1)) {
    return CALL(Question_Ask, p1, 7, 0, 0);
}
