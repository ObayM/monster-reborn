#include "../types/std.h"

GAME_REF_RELEASE(0x421fb0, SharedRef_ReleaseLanGame, CALL(LanGame_Destruct, obj); CALL(Mem_Free, obj))
