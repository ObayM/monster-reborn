/* Side deck change between duels */
#include "../types/asset_list.h"
#include "../types/card_tile.h"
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

/* Returns the card on the tile the mouse points at when it is not the one the details panel shows, and a deck row has cards */
GAME_FN(0x476230, THISCALL, int32_t, SideDeck_GetPointedCard, (SideDeck *self))
{
    /* an object inside Game, layout not worked out */
    uint8_t *game = (uint8_t *)(uintptr_t)self->game;
    uint8_t *table = game + 0x248;
    uint32_t *vtbl = (uint32_t *)*(uint32_t *)table;
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_THIS(vtbl[1], table, frame + 0x10, frame + 0x0c);

    CardTile *pointed = DeckTable_PointedTile;
    uint32_t shown_card = self->card_info.info.shown_card;
    for (int deck_row = 0; deck_row < 4; deck_row++) {
        Vector *row = &self->table.rows[deck_row];
        if (row->first == NULL)
            continue;
        if (((uint32_t)(row->last - row->first) & 0xfffffff0u) == 0)
            continue;
        if (pointed == NULL)
            continue;

        uint32_t pointed_card = FIELD(uint32_t, pointed, 0x50);
        if (shown_card != pointed_card)
            return (int32_t)pointed_card;
    }
    return -1;
}

/* the surface of a layer of the stage, made the size of the screen when first asked for */
static inline Surface *Stage_Layer(Stage *stage, int32_t number) {
    SharedRef *layer = &stage->layers[number];
    if (!layer->obj) {
        CALL(SharedRef_Set, layer, CALL(Surface_MakeNew));
        VCALL((Surface *)layer->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)layer->obj)->keep_pixels = 1;
    }
    return (Surface *)layer->obj;
}

/* a frame of the side deck screen: the card under the resting pointer, drawing, and the button that ends it */
GAME_FN(0x4762b0, THISCALL, void, SideDeck_Update, (SideDeck *self, Surface *screen)) {
    int32_t mouse[2] = {0, 0};
    int32_t size[2] = {0, 0};

    VCALL(&((Game *)self->game)->mouse, 4, &mouse[0], &mouse[1]);

    if (DeckTable_Current->anim_state == 0 && self->last_mouse_x == mouse[0] && self->last_mouse_y == mouse[1]) {
        if (self->still_frames++ == 3 || DeckTable_PointedTile != 0) {
            int32_t card = CALL(SideDeck_GetPointedCard, self);
            if (card > 0 && card < 0x45b && FIELD(uint8_t, DeckTable_PointedTile, 4) != 0) {
                if (card > 0x459)
                    card = 0x45a;
                VCALL(&self->card_info, CARDINFO_SET_CARD, card);
            }
        }
    } else {
        self->still_frames = 0;
    }
    self->last_mouse_x = mouse[0];
    self->last_mouse_y = mouse[1];

    Vector *windows = &self->windows.windows;
    if (!windows->first || (windows->last - windows->first) >> 4 == 0) {
        VCALL(&self->table, 0);
        self->back.enabled = 1;
    } else {
        self->back.enabled = 0;
    }

    CALL(ScreenObject_UpdateAll, 1);
    CALL(WindowStack_RemoveClosed, &self->windows);

    uint32_t vtbl = screen->vtbl; /* read before the picture is loaded */
    int32_t part[4] = {0, 0, 467, 600}; /* left, top, right, bottom */
    uint32_t background = CALL(ImageList_Get, &self->background.list, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), screen, background, 0xd9, 0, part, 0, 0);

    Surface *side = (Surface *)CALL(ImageList_Get, &self->background.list, 0x12);
    VCALL(side, SURFACE_GET_SIZE, &size[0], &size[1]);
    side = (Surface *)CALL(ImageList_Get, &self->background.list, 0x12);
    VCALL(screen, SURFACE_DRAW, side, 800 - size[0], 0, 0, 0, 0);

    CALL(ScreenObject_DrawAll, screen, 1);

    if (!self->back.clicked)
        return;
    self->back.clicked = 0;

    if (CALL(DeckTable_HasBadSize, DeckTable_Current) == 0) {
        CALL(DeckTable_StoreDeck, DeckTable_Current);
        Surface *snapshot = Stage_Layer(&((Game *)self->game)->stage, 1);
        VCALL(snapshot, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
        CALL(Transition_Start, &((Game *)self->game)->stage, 0x13, 0x10, 0, 0x100);
        CALL(Duel_SetUp, 2, 0);
        VCALL(FIELD(uint32_t, self, 0x04), 0, 7);
        FIELD(uint8_t, Game_Instance, 0x389) = 1;
        CALL(Sound_Play, 0x10000001, 0);
    } else {
        CALL(WindowStack_Open, &self->windows, WINDOW_NOTICE_SWAP_ERROR, 400, 300);
        CALL(Sound_Play, 0x10000003, 0);
    }
}
