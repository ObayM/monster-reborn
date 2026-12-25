#include "../decomp.h"

/* constructs each entry of the static hand position table */
GAME_FN(0x45c0e0, CDECLCALL, uint32_t, Hand_ConstructPositions, (void)) {
    return CALL(Array_ConstructEach, ADDR(Hand_Positions), 0x10, 2, AT_Vector_ConstructElement, AT_Vector_Free);
}
