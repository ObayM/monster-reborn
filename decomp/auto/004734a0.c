#include "../decomp.h"

/* constructs 2 elements of 0x10 bytes at QuestionWindow_Layouts using constructor RefString_Tidy */
GAME_FN(0x4734a0, CDECLCALL, uint32_t, QuestionWindow_DestructLayouts, (void)) {
    return CALL(Array_DestructEach, 0x5f3348u, 0x10u, 2u, AT_RefString_Tidy);
}
