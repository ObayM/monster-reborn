#include "../decomp.h"

/* constructs the two strings that hold both players' names */
GAME_FN(0x44b8f0, CDECLCALL, uint32_t, Lan_ConstructNames, (void)) {
    return CALL(Array_ConstructEach, ADDR(Lan_MyName), 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);
}
