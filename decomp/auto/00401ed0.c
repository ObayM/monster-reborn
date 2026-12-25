#include "../decomp.h"

GAME_FN(0x401ed0, CDECLCALL, uint32_t, DialogIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, (void *)0x5f24e8);
}
