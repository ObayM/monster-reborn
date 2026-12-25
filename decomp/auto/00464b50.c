#include "../types/card_tile.h"
#include "../types/image_list.h"

/* destructor: drops the tile's claim on the shared card pictures, and frees the picture lists once the last tile is gone */
GAME_FN(0x464b50, THISCALL, uint32_t, CardTile_Destruct, (CardTile *self)) {
    self->sprite.vtbl = ADDR(CardArt_Vtable);
    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
