#include "../decomp.h"

GAME_FN(0x45d2b0, CDECLCALL, uint32_t, ObjectList_RegisterSetExit, (void)) {
    return CALL(Exit_Register, AT_ObjectList_DestructSet);
}
