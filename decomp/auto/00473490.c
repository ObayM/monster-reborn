#include "../decomp.h"

/* registers the callback at QuestionWindow_DestructLayouts with the runtime routine at Exit_Register */
GAME_FN(0x473490, CDECLCALL, uint32_t, QuestionWindow_RegisterLayoutsExit, (void)) {
    return CALL(Exit_Register, AT_QuestionWindow_DestructLayouts);
}
