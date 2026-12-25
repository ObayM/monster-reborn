#include "../decomp.h"

/* constructor: runs the base constructor then installs this class's vtable */
GAME_FN(0x417f80, THISCALL, uint32_t *, ImageList_ConstructBase, (uint32_t *self)) {
    CALL(AssetList_Construct, self);
    self[0] = ADDR(ImageList_BaseVtable);
    return self;
}
