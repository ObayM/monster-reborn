#include "../decomp.h"

/* calls one function, then tail-jumps to another */
GAME_FN(0x45d280, CDECLCALL, uint32_t, ObjectList_StaticInit, (void)) {
    CALL(ObjectList_ConstructSet);
    return CALL(ObjectList_RegisterSetExit);
}
