#include "../decomp.h"

/* Builds the object set once and registers its cleanup at exit. */
GAME_FN(0x45d280, CDECLCALL, uint32_t, ObjectList_StaticInit, (void)) {
    CALL(ObjectList_ConstructSet);
    return CALL(ObjectList_RegisterSetExit);
}
