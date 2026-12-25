/* Card details panel of the deck editor */
#include "../types/asset_list.h"
#include "../types/deck_card_info.h"
#include "../types/game_mouse.h"
#include "../pictures.h"

/* Builds the deck card panel and every object embedded in it. */
GAME_FN(0x46ee40, THISCALL, DeckCardInfo *, DeckCardInfo_Construct, (DeckCardInfo *self)) {
    CALL(CardInfo_Construct, &self->info);

    self->mode = 0;
    self->turn_time = 0x80;
    self->turn_state = 0;
    self->previous_card = -1;

    CALL(AssetList_Construct, &self->pictures);
    self->pictures.list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &self->pictures.list.images);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;

    self->pictures.name.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, &self->picture);
    CALL(DetailBar_Construct, &self->scroll);

    self->info.vtbl = ADDR(DeckCardInfo_Vtable);
    CALL(DeckCardInfo_SetMode, self, 1);
    VCALL(&self->picture, SURFACE_CREATE_CLEARED, 0xd9, 0x258, 0);

    self->picture.keep_pixels = 1;
    self->info.left = 0x11;
    self->info.top = 0x186;
    self->info.right = 0xb4;
    self->info.bottom = 0x21a;
    self->info.scroll = (DetailScrollBar *)&self->scroll;

    return self;
}

/* Shows a card and puts the text scroll bar back to the top. */
GAME_FN(0x46ef70, THISCALL, uint32_t, DeckCardInfo_SetCard, (DeckCardInfo *self, uint32_t card)) {
    self->info.card = card;
    self->scroll.value = 0;
    return card;
}

GAME_DELETE(0x46ef90, DeckCardInfo_Delete, DeckCardInfo_Destruct)

/* Destroys the deck card details panel and everything it owns: the scroll bar's layout,
 * the card picture surface and the base CardInfo object inside it. */
GAME_FN(0x46efb0, THISCALL, uint32_t, DeckCardInfo_Destruct, (DeckCardInfo *self)) {
    /* the scroll bar's layout: its name, its pictures, then the layout itself */
    CALL(String_Tidy, &self->scroll.pictures.name, 1);
    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->scroll.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures);

    /* the scroll bar itself */
    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);
    CALL(Surface_Destruct, &self->picture);

    /* lets go of the layout name at self + 0x270, written out as the destructor does it */
    {
        uint32_t text = *(uint32_t *)((uint8_t *)self + 0x270);
        if (text != 0) {
            uint8_t *users = (uint8_t *)(text - 1);
            uint8_t count = *users;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(count - 1);
            }
        }
    }
    *(uint32_t *)((uint8_t *)self + 0x270) = 0;
    *(uint32_t *)((uint8_t *)self + 0x274) = 0;
    *(uint32_t *)((uint8_t *)self + 0x278) = 0;

    /* the panel's own pictures */
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures);

    /* the base CardInfo object */
    self->info.vtbl = ADDR(CardInfo_Vtable);
    FIELD(uint32_t, self->info.text_sprite, 0) = ADDR(TextLayoutRef_BaseVtable) + 0x30;
    CALL(Font_Destruct, self->info.text_sprite + 0x80);
    CALL(Surface_Destruct, (Surface *)self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);
    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);

    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, &self->info.art_user_vtbl);
    return CALL(ScreenObject_Destruct, self);
}

/* Editing or side deck change, loads the matching layout. */
GAME_FN(0x46f1d0, THISCALL, void, DeckCardInfo_SetMode, (DeckCardInfo *self, int32_t mode)) {
    self->mode = mode;
    const char *name;
    if (mode == 1) {
        name = (const char *)STR(0x5ec478, "deck_c/kaban_swap.txt");
    } else {
        name = (const char *)STR(0x5ec490, "deck_c/kaban_detail.txt");
    }
    CALL(ImageList_LoadGameFile, &self->pictures, name);
    Game_FrameCount = 0;
    self->info.name_color = 0x7e3510;
    self->info.type_color = 0x7e;
    self->info.text_color = 0x101010;
    self->info.stats_color = 0x101010;
}

/* Ticks the detail panel's scroll bar, turns wheel movement into page scrolling,
 * and starts the card turn animation when the shown card changes */
GAME_FN(0x46f230, THISCALL, uint32_t, DeckCardInfo_Update, (DeckCardInfo *self)) {
    ThinScrollBar *scroll = &self->scroll;
    CALL_THIS(*(uint32_t *)(scroll->control.vtbl + 0x34), scroll);

    GameMouse *mouse = Mouse_Object;
    int32_t values[2] = {0, 0};
    CALL_THIS(*(uint32_t *)(mouse->vtbl + 4), mouse, &values[0], &values[1]);

    if (values[0] < 0xe0 || FIELD(uint32_t, DeckTable_Current, 0xbf4) != 0) {
        mouse = Mouse_Object;
        int32_t direction = (int32_t)CALL_THIS(*(uint32_t *)(mouse->vtbl + 0x44), mouse);
        if (direction > 0) {
            if (scroll->enabled) {
                int32_t value = scroll->value - scroll->page;
                if (value <= scroll->min) value = scroll->min;
                scroll->value = value;
            }
        } else if (direction < 0) {
            if (scroll->enabled) {
                int32_t value = scroll->page + scroll->value;
                if (value >= scroll->max) value = scroll->max;
                scroll->value = value;
            }
        }
    }

    int32_t shown_card = self->info.shown_card;
    if (shown_card != self->info.card) {
        self->previous_card = shown_card;
        int32_t state = self->turn_state;
        switch (state) {
        case 0:
            self->turn_state = 1;
            self->turn_time = 0xf0;
            return 0;
        case 2:
            self->turn_state = 3;
            self->turn_time = 0x100;
            return 2;
        default:
            self->turn_state = 1;
            self->turn_time = 0;
            return state;
        }
    }
    return shown_card;
}

GAME_FN(0x46f330, THISCALL, uint32_t, DeckCardInfo_DrawFrameRow, (DeckCardInfo *self, uint32_t target, uint32_t flags)) {
    int index = 1;
    uint32_t pic = picture(&self->pictures, &index);
    return CALL_THIS(VIRTUAL(target, 0xc), target, pic, 0xb, flags, 0, 0, 0);
}

/* v / 2 */
static int32_t Half(int32_t v)
{
    return (v - (v >> 31)) >> 1;
}

/* has the list load picture number *slot and returns it. loader is list->ref.obj, it may change the number */
static Surface *LoadPicture(ImageList *list, void *loader, uint32_t *slot)
{
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(list, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)list)->age.data)[*slot] = 0;
    return (Surface *)((OwnedPtr *)list->images.first)[*slot].ptr;
}

/* The card picture, turning over when the card changes. */
GAME_FN(0x46f390, THISCALL, void, DeckCardInfo_DrawCard, (DeckCardInfo *self, Surface *dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot = (uint32_t *)(frame + 0x10);
    int32_t *turned_size = (int32_t *)(frame + 0x10);   /* width and height, shares the first word with slot */
    int32_t *width = (int32_t *)(frame + 0x18);
    int32_t *height = (int32_t *)(frame + 0x1c);
    uint32_t *card = (uint32_t *)(frame + 0x24);

    int32_t state = self->turn_state;
    if (state == 1) {
        int32_t time = self->turn_time + 0x10;
        self->turn_time = time;
        if (time >= 0x100)
            time = 0x100;
        self->turn_time = time;
        if (time > 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                Layout *cards = CardArt_FullList;
                VCALL(cards, ASSETLIST_UNLOAD, previous);
            }
            self->previous_card = self->info.card;
        }
        if (self->turn_time == 0x100)
            self->turn_state = 2;
    } else if (state == 3) {
        int32_t time = self->turn_time - 0x10;
        self->turn_time = time;
        if (time <= 0)
            time = 0;
        self->turn_time = time;
        if (time < 0x80) {
            int32_t previous = self->previous_card;
            if (previous > 0 && previous != self->info.card) {
                Layout *cards = CardArt_FullList;
                VCALL(cards, ASSETLIST_UNLOAD, previous);
            }
            self->previous_card = self->info.card;
        }
        if (self->turn_time == 0)
            self->turn_state = 4;
    }

    ImageList *cards = &CardArt_FullList->list;
    *slot = self->previous_card;
    Surface *picture = LoadPicture(cards, cards->ref.obj, slot);
    VCALL(picture, SURFACE_GET_SIZE, width, height);

    int32_t time = self->turn_time;
    if (time == -1) {
        VCALL(dst, SURFACE_DRAW, &self->picture, 0, 0, 0, 0, 0);
        return;
    }

    if (time == 0 || time == 0x100) {
        /* the turn is over: lay the back and the card onto the panel's own picture */
        void *loader = self->pictures.list.ref.obj;
        *slot = 0;
        Surface *back = LoadPicture(&self->pictures.list, loader, slot);
        CALL(Surface_BlitConvert, &self->picture, back, 0, 0, 0, 0, 0);

        cards = &CardArt_FullList->list;
        *slot = self->previous_card;
        Surface *face = LoadPicture(cards, cards->ref.obj, slot);
        CALL(Surface_BlitConvert, &self->picture, face, 7, 0x59, 0, 0, 0);

        VCALL(dst, SURFACE_DRAW, &self->picture, 0, 0, 0, 0, 0);
        self->turn_time = -1;
        return;
    }

    /* mid-turn: the back of a card first, then the card turned by the angle the turn time gives */
    void *loader = self->pictures.list.ref.obj;
    *slot = 0;
    Surface *back = LoadPicture(&self->pictures.list, loader, slot);
    VCALL(dst, SURFACE_DRAW, back, 0, 0, 0, 0, 0);

    int32_t angle = self->turn_time;
    cards = &CardArt_FullList->list;
    int32_t scale;

    if (angle >= 0x80) {
        *card = self->previous_card;
        scale = FIELD(int32_t, Math_Cosines, ((angle - 0x100) & 0x1ff) * 4);
        turned_size[1] = *height;
        turned_size[0] = (scale * *width) >> 16;
    } else {
        int32_t shown = self->previous_card;
        scale = FIELD(int32_t, Math_Cosines, (-angle & 0x1ff) * 4);
        turned_size[1] = *height;
        turned_size[0] = (scale * *width) >> 16;
        *card = shown;
    }

    Surface *turned = LoadPicture(cards, cards->ref.obj, card);

    int32_t turned_width = turned_size[0];
    int32_t x = Half(*width) - Half(turned_width) + 7;
    uint32_t fade = (scale * 207) >> 16;
    fade = (fade & 0xffffff00) | ((fade + 0x30) & 0xff);

    VCALL(dst, 0x18, turned, x, 0x59, fade, 0, turned_size, 0);
}

/* forwards this and one argument to CardInfo_Draw */
GAME_FN(0x46f790, THISCALL, uint32_t, DeckCardInfo_DrawText, (DeckCardInfo *self, uint32_t arg)) {
    return CALL(CardInfo_Draw, self, arg);
}
