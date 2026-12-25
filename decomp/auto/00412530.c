#include "../types/std.h"

GAME_REF_RELEASE(0x412530, SharedRef_ReleaseSceneStack, CALL(SceneScript_Destruct, obj); CALL(Mem_Free, obj))
