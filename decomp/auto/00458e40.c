#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/image_list.h"
#include "../types/keys.h"
#include "../pictures.h"

/* initializes the ending screen: loads ending/ending.txt into the panel and resets its state */
GAME_FN(0x458e40, THISCALL, uint32_t, Ending_Init, (uint8_t *self)) {
    uint32_t *count = (uint32_t *)(guest_frame() + 8);
    Game *game = FIELD(Game *, self, 0xc);
    FIELD(uint8_t *, self, 0x9c) = self;
    CALL(KeyBindings_IgnoreUntilUpdate, (GameKeys *)game->keys);
    game = FIELD(Game *, self, 0xc);
    VCALL(&game->mouse, 0x18);

    ImageList *list = (ImageList *)(self + 0x10);
    CALL(ImageList_LoadGameFile, list, STR(0x5ebe44, "ending/ending.txt"));
    void *ref = list->ref.obj;
    uint32_t vtbl = FIELD(uint32_t, ref, 0);
    *count = 1;
    CALL_THIS(FIELD(uint32_t, vtbl, 0), ref, count);
    uint32_t index = *count;

    VCALL(list, ASSETLIST_USE, index, 0xffffffff);
    ((int32_t *)((AssetList *)list)->age.data)[index] = 0;

    Surface *picture = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
    uint32_t result = VCALL(picture, SURFACE_SET_KEY_BYTES, 0xff, 0xff, 0xff);

    FIELD(uint32_t, self, 0xa0) = 0;
    return result;
}
