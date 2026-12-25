#include "../types/std.h"

GAME_REF_RELEASE(0x543ea0, SharedRef_ReleaseArchive, CALL(Archive_Destruct, obj); CALL(Mem_Free, obj))
