#include "../types/game.h"
#include "../types/side_deck.h"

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
