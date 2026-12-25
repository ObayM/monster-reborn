#include "../decomp.h"

/* construct array of 2 objects at Lan_MyName */
GAME_FN(0x44b8f0, CDECLCALL, uint32_t, Lan_ConstructNames, (void)) {
    return CALL(Array_ConstructEach, 0x5f3260, 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);
}
