#include "../decomp.h"

/* sets the object's vtable pointer to WavFile_BaseVtable */
GAME_FN(0x492630, THISCALL, void, WavFile_ConstructBase, (uint32_t *self)) {
    self[0] = ADDR(WavFile_BaseVtable);
}
