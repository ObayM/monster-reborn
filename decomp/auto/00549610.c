#include "../decomp.h"

/* destructor helper: run cleanup, optionally free the object if flag bit 0 is set */
GAME_FN(0x549610, THISCALL, void *, AssetList_Delete, (void *self, uint8_t flags)) {
    CALL(AssetList_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
