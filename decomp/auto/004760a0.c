#include "../types/asset_list.h"
#include "../types/game.h"
#include "../pictures.h"
#include "../types/side_deck.h"

/* ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline Surface *Layout_Picture(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    return ((OwnedPtr *)layout->list.images.first)[*index].ptr;
}

/* sets up the side deck screen: background layout, back button, deck table, then a sound */
GAME_FN(0x4760a0, THISCALL, uint32_t, SideDeck_Start, (SideDeck *self)) {
    String wallpaper = {0};
    String folder = {0};
    uint8_t wallpaper_alloc = 0;
    uint8_t folder_alloc = 0;
    String path = {0};
    int32_t index = 0;
    int32_t height = 0, width = 0;

    SideDeck_Current = self;
    Game *game = (Game *)self->game;
    CALL(KeyBindings_IgnoreUntilUpdate, game->keys);
    VCALL(&game->mouse, 0x18);

    uint32_t file_ref = CALL(String_Construct, &wallpaper, STR(0x5ec3d8, "deck_c/kabegami.txt"), &wallpaper_alloc);
    uint32_t folder_ref = CALL(String_Construct, &folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, &path, folder_ref, file_ref);
    VCALL(&self->background, 0, FIELD(uint32_t, &path, 0), (uint32_t)path.text, path.length, path.room);
    CALL(String_Tidy, &folder, 1);
    CALL(String_Tidy, &wallpaper, 1);

    CALL(DeckCardInfo_SetMode, &self->card_info, 1);
    uint32_t mouse = CALL(Mouse_Get);
    /* an InputRef to the mouse, passed by value */
    CALL(Button_Load, &self->back, STR(0x5ec44c, "deck_c/btn_back.txt"), ADDR(InputRef_Vtable), mouse, 0, 0);

    Surface *picture = Layout_Picture(&self->background, &index);
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    /* unknown_48c is a surface, made the size of the first picture */
    VCALL((Surface *)self->unknown_48c, SURFACE_CREATE_CLEARED, width, height, 0);

    CALL(DeckTable_Load, &self->table, 1, 1);
    FIELD(uint8_t, Game_Instance, 0x389) = 0;
    return CALL(Sound_Play, 0x20000003, 0xf);
}
