#include "../decomp.h"

/* builds the question window's layouts once, then registers their exit handler */
GAME_FN(0x473330, THISCALL, uint32_t, QuestionWindow_StaticInit, (uint32_t self)) {
    CALL(QuestionWindow_ConstructLayouts, self);
    return CALL(QuestionWindow_RegisterLayoutsExit);
}
