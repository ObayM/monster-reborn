#include "../types/game_file.h"

/* installs the base class vtable pointer */
GAME_FN(0x540f00, THISCALL, void, GameFile_DestructBase, (GameFile *file)) {
    file->vtbl = ADDR(GameFile_BaseVtable);
}
