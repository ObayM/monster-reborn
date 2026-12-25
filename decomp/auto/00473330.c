#include "../decomp.h"

/* calls QuestionWindow_ConstructLayouts(this), then tail-calls QuestionWindow_RegisterLayoutsExit */
GAME_FN(0x473330, THISCALL, uint32_t, QuestionWindow_StaticInit, (uint32_t self)) {
    CALL(QuestionWindow_ConstructLayouts, self);
    return CALL(QuestionWindow_RegisterLayoutsExit);
}
