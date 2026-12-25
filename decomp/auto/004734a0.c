#include "../decomp.h"

/* destroys the two layout strings by running RefString_Tidy on each of them */
GAME_FN(0x4734a0, CDECLCALL, uint32_t, QuestionWindow_DestructLayouts, (void)) {
    return CALL(Array_DestructEach, ADDR(QuestionWindow_Layouts), 0x10, 2, AT_RefString_Tidy);
}
