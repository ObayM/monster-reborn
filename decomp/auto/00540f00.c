#include "../decomp.h"

/* installs the class vtable pointer at offset 0 */
GAME_FN(0x540f00, THISCALL, void, GameFile_DestructBase, (uint32_t *self)) {
    self[0] = ADDR(GameFile_BaseVtable);
}
