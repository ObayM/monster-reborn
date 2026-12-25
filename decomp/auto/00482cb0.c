#include "../types/std.h"

GAME_REF_RELEASE(0x482cb0, SharedRef_ReleaseKey, CALL(NamedEntry_Destruct, obj); CALL(Mem_Free, obj))
