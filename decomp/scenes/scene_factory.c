/* Makes and destroys every screen */
#include "../types/asset_list.h"
#include "../types/button.h"
#include "../types/card_info.h"
#include "../types/deck_table.h"
#include "../types/direct_input.h"
#include "../types/lan_screen.h"
#include "../types/number_font.h"
#include "../pictures.h"
#include "../types/tutorial.h"

/* Creates one of the 13 screens by number, stamps the owner pointer at offset 0xc and returns it */
GAME_FN(0x483500, THISCALL, uint32_t, SceneFactory_CreateScene, (uint32_t owner, uint32_t type)) {
    uint32_t result = 0;

    switch (type) {
    case SCREEN_INTRO: {
        IntroScreen *screen = (IntroScreen *)CALL(Mem_Alloc, sizeof(IntroScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(Layout_Construct, &screen->pictures);
            screen->screen.vtbl = ADDR(IntroScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_MOVIE: {
        MovieScreen *screen = (MovieScreen *)CALL(Mem_Alloc, sizeof(MovieScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(MovieRef_Construct, &screen->movie);
            screen->screen.vtbl = ADDR(MovieScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_TITLE: {
        TitleScreen *screen = (TitleScreen *)CALL(Mem_Alloc, sizeof(TitleScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(Layout_Construct, &screen->pictures);
            CALL(Layout_Construct, &screen->options);
            CALL(VolumeSlider_Construct, &screen->volume);
            CALL(SharedRef_ConstructFileWindow, &screen->file_window, 0, 0);
            CALL(SharedRef_ConstructMessageBox, &screen->message_box, 0, 0);
            screen->screen.vtbl = ADDR(TitleScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_DUEL: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x1348);
        if (screen) {
            result = CALL(DuelField_Construct, screen);
        }
        break;
    }
    case SCREEN_RESULT: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x100);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(ObjectList_Construct, screen + 0x18);
            CALL(DuelEndBanner_Construct, screen + 0x2c);
            CALL(SharedRef_ConstructQuestionWindow, screen + 0xd0, 0, 0);
            CALL(SharedRef_ConstructMessageBox, screen + 0xe0, 0, 0);
            CALL(SharedRef_ConstructFileWindow, screen + 0xf0, 0, 0);
            *(uint32_t *)screen = ADDR(ResultScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_TRUNK: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x450);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(CardArt_ConstructBase, screen + 0x10);
            CALL(AlbumCardInfo_Construct, screen + 0x14);
            CALL(NumberFont_Construct, screen + 0x370, 0, 10);
            CALL(Layout_Construct, screen + 0x37c);
            CALL(IntArray_Construct, screen + 0x444);
            *(uint32_t *)screen = ADDR(TrunkScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_BUST_UP: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x24);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(ObjectList_Construct, screen + 0x10);
            *(uint32_t *)screen = ADDR(BustUpScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_JANKEN: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x2bc);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(Layout_Construct, screen + 0x10);
            CALL(Array_ConstructEach, screen + 0x104, 0xdc, 2, AT_TextSprite_Init, AT_TextSprite_Destruct);
            *(uint32_t *)screen = ADDR(JankenScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_DECK_EDIT: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x61f4);
        if (screen) {
            result = CALL(DeckEdit_Construct, screen);
        }
        break;
    }
    case SCREEN_TUTORIAL_MENU: {
        TutorialMenu *screen = (TutorialMenu *)CALL(Mem_Alloc, sizeof(TutorialMenu));
        if (screen) {
            uint32_t vector_arg[4];
            CALL(Screen_Construct, screen);
            CALL(Layout_Construct, &screen->pictures);
            CALL(Balloon_Construct, &screen->balloon);
            CALL(TutorialBustUp_Construct, &screen->bust_up, 0);
            /* the vector was passed by value: its first word is the type, the rest are the caller's stack */
            vector_arg[0] = type;
            vector_arg[1] = ORIG_STACK(uint32_t, 0x20);
            vector_arg[2] = ORIG_STACK(uint32_t, 0x24);
            vector_arg[3] = ORIG_STACK(uint32_t, 0x28);
            CALL(Vector_ConstructWithAlloc, &screen->unknown_220, vector_arg);
            screen->screen.vtbl = ADDR(TutorialMenu_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_SIDE_DECK: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x1210);
        if (screen) {
            result = CALL(SideDeckScreen_Construct, screen);
        }
        break;
    }
    case SCREEN_LAN: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0xc08);
        if (screen) {
            result = CALL(LanScreen_Construct, screen);
        }
        break;
    }
    case SCREEN_ENDING: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0xa4);
        if (screen) {
            result = CALL(EndingScreen_Construct, screen);
        }
        break;
    }
    default:
        result = 0;
        break;
    }

    *(uint32_t *)(result + 0xc) = *(uint32_t *)(owner + 4);
    return result;
}

/* First instance creates the shared number font and loads "Mege/y/duel/font/number.txt". */
GAME_FN(0x4839b0, THISCALL, uint32_t, NumberFont_Construct, (uint32_t *self, uint32_t glyphs, uint32_t columns)) {
    uint32_t *pictures;
    uint32_t file_name[4];
    uint32_t prefix[4];
    uint32_t path[4];
    uint8_t file_alloc, prefix_alloc;
    uint32_t users;
    uint32_t file_text, prefix_text;

    self[0] = ADDR(NumberFont_Vtable);
    users = NumberFont_Users;
    NumberFont_Users = users + 1;
    if (users == 0) {
        pictures = (uint32_t *)CALL(Mem_Alloc, 0x8c);
        if (pictures != NULL) {
            CALL(AssetList_Construct, pictures);
            pictures[0] = ADDR(ImageList_BaseVtable);
            CALL(Vector_Construct, (uint8_t *)pictures + 0x5c);
            pictures[0] = ADDR(ImageList_Vtable);
            FIELD(uint8_t, pictures, 0x6c) = 0;
            FIELD(uint32_t, pictures, 0x78) = 0;
            FIELD(uint32_t, pictures, 0x74) = 0;
            FIELD(uint32_t, pictures, 0x70) = 0;
            FIELD(uint8_t, pictures, 0x7c) = (uint8_t)glyphs;
            CALL(String_Tidy, (uint8_t *)pictures + 0x7c, 0);
            pictures[0] = ADDR(Layout_Vtable);
        }
        GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures)) = pictures;
        file_text = CALL(String_Construct, file_name, (const char *)STR(0x5eb7d4, "duel/font/number.txt"), &file_alloc);
        prefix_text = CALL(String_Construct, prefix, (const char *)STR(0x5eb5e0, "Mege/y/"), &prefix_alloc);
        CALL(String_Concat, path, prefix_text, file_text);
        CALL_THIS(((uint32_t *)pictures[0])[0], pictures, path[0], path[1], path[2], path[3]);
        CALL(String_Tidy, prefix, 1);
        if (file_name[1] != 0) {
            uint8_t *refcount = (uint8_t *)file_name[1] - 1;
            uint8_t count = *refcount;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, refcount);
            } else {
                *refcount = (uint8_t)(count - 1);
            }
        }
    }
    self[1] = glyphs;
    self[2] = columns;
    return (uint32_t)self;
}

/* constructs the global game state object and its many subobjects */
GAME_FN(0x483da0, THISCALL, uint32_t, DeckEdit_Construct, (uint8_t *self)) {
    uint8_t alloc_storage[2];
    Screen *screen = (Screen *)self;
    Layout *pictures = (Layout *)(self + 0x10);

    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);
    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    alloc_storage[0] = ORIG_STACK(uint8_t, 0x12);
    alloc_storage[1] = ORIG_STACK(uint8_t, 0x13);
    CALL(Vector_ConstructWithAlloc, (Vector *)&pictures->name, &alloc_storage[0]);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        uint32_t raw = CALL(Mem_Alloc, sizeof(Layout));
        CardArt_FullList = raw ? (Layout *)CALL(Layout_Construct, (Layout *)raw) : NULL;
        raw = CALL(Mem_Alloc, sizeof(Layout));
        CardArt_MiniList = raw ? (Layout *)CALL(Layout_Construct, (Layout *)raw) : NULL;

        uint32_t text[4];   /* a std::string on the stack, passed by value to the load calls */
        *(uint8_t *)text = alloc_storage[0];
        CALL(String_Tidy, text, 0);
        const char *path = (const char *)STR(0x5eb89c, "Mege/card/list_card.txt");
        uint32_t length = 0;
        while (path[length] != 0) length++;
        CALL(String_AssignN, text, path, length);
        VCALL(CardArt_FullList, 0, text[0], text[1], text[2], text[3]);

        CALL(String_Construct, text, STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_storage[1]);
        VCALL(CardArt_MiniList, 0, text[0], text[1], text[2], text[3]);

        Surface *picture = (Surface *)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));
        picture = (Surface *)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(TrunkPanel_Construct, self + 0x48c);
    CALL(Surface_Construct, (Surface *)(self + 0x5254));
    CALL(Surface_Construct, (Surface *)(self + 0x52dc));
    CALL(DeckTable_Construct, (DeckTable *)(self + 0x536c));

    SharedRef *file_window = (SharedRef *)(self + 0x5f68);
    file_window->obj = 0;
    file_window->vtbl = ADDR(FileWindowRef_Vtable);
    file_window->prev = 0;
    file_window->next = 0;

    Button *button = (Button *)(self + 0x5f78);
    CALL(ScreenObject_Construct, button, 1);
    CALL(Layout_Construct, &button->pictures);
    CALL(SharedRef_ConstructInput, &button->input, 0, 0);
    button->offset_x = 0;
    button->offset_y = 0;
    button->draw_mode = 0;
    button->vtbl = ADDR(Button_Vtable);
    button->by_left = 1;
    button->by_right = 0;
    button->pointed_at = 0;
    button->is_default = 0;
    button->released = 0;
    button->down = 0;
    button->enabled = 1;
    button->clicked = 0;

    CALL(Button_Construct, self + 0x6040);
    CALL(Button_Construct, self + 0x6108);
    CALL(SharedRef_ConstructPanel, self + 0x61d4, 0, 0);
    CALL(Vector_Construct, self + 0x61e4);

    DialogList_Current = (uint32_t)(self + 0x61d4);
    screen->vtbl = ADDR(DeckEdit_Vtable);
    return (uint32_t)self;
}

static void RefVector_Free(Vector *refs) {
    CALL_THIS(AT_Vector_DestroyRefs, refs, refs->first, refs->last);
    CALL(Mem_Free, refs->first);
    refs->first = NULL;
    refs->last = NULL;
    refs->end = NULL;
}

/* leaves the ring of a shared pointer, the last one out deletes the object */
static void release_shared_inline(uint8_t *p) {
    uint32_t next = FIELD(uint32_t, p, 0x8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 0x4);
            if (obj != 0) {
                uint8_t *objp = (uint8_t *)(uintptr_t)obj;
                uint32_t vtbl = FIELD(uint32_t, objp, 0x0);
                uint32_t fn = FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0x0);
                CALL_THIS(fn, objp, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)next, 0xc) = prev;
            /* both are read again, the store above may have moved them */
            uint32_t prev2 = *(volatile uint32_t *)(p + 0xc);
            uint32_t next2 = *(volatile uint32_t *)(p + 0x8);
            FIELD(uint32_t, (uint8_t *)(uintptr_t)prev2, 0x8) = next2;
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 0x8) = 0;
    }
}

/* destructor of the deck editor screen: drops every row, the undo ring, the dialogs and the pictures */
GAME_FN(0x484090, THISCALL, uint32_t, DeckScreen_Destruct, (DeckTable *self)) {
    self->vtbl = ADDR(DeckTable_Vtable);

    RefVector_Free(&self->flying);

    uint8_t *outline = self->select_box.outline;
    CALL(Surface_Destruct, outline + 0xa0);
    Layout *outline_pictures = (Layout *)(outline + 0x14);
    CALL(String_Tidy, &outline_pictures->name, 1);
    CALL(ImageList_Destruct, outline_pictures);
    CALL(ScreenObject_Destruct, outline);

    RefVector_Free(&self->badges);

    self->side_counter.vtbl = ADDR(SideBalanceRef_Vtable);
    CALL(SharedRef_Release, &self->side_counter);
    self->side_counter.vtbl = ADDR(BaseRef_Vtable);

    self->dialog.vtbl = ADDR(PanelRef_Vtable);
    release_shared_inline((uint8_t *)&self->dialog);
    self->dialog.obj = NULL;
    self->dialog.vtbl = ADDR(BaseRef_Vtable);

    CALL(Array_DestructEach, &self->undo, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, &self->type_ahead, sizeof(TypeAhead), 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, &self->counts, sizeof(Label), 8, AT_Label_Destruct);

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->pictures, 0x7fffffff);

    Vector *images = &self->pictures.list.images;
    CALL(OwnVec_DeleteAll, images);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, &self->pictures.list);

    CALL(Array_DestructEach, &self->shown, sizeof(Vector), 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, &self->all, sizeof(Vector), 4, AT_Vector_DestroyAll);

    self->trunk_card.vtbl = ADDR(TileRef_Vtable);
    release_shared_inline((uint8_t *)&self->trunk_card);
    self->trunk_card.obj = NULL;
    self->trunk_card.vtbl = ADDR(BaseRef_Vtable);

    return CALL(Array_DestructEach, &self->rows, sizeof(Vector), 4, AT_Vector_DestroyAll);
}

/* Builds the side deck screen and creates the shared full-size and miniature card lists on first use. */
GAME_FN(0x484330, THISCALL, uint32_t *, SideDeckScreen_Construct, (uint8_t *self)) {
    uint8_t alloc_layout = ORIG_STACK(uint8_t, 0x0d);
    uint8_t alloc_full = ORIG_STACK(uint8_t, 0x0e);
    uint8_t alloc_mini = ORIG_STACK(uint8_t, 0x0f);

    Screen *screen = (Screen *)self;
    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);

    Layout *pictures = &FIELD(Layout, self, 0x10);
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = alloc_layout;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

    uint32_t old_users = CardArt_Users;
    CardArt_Users = old_users + 1;

    if (old_users == 0) {
        union { uint32_t word[4]; String string; } path;

        uint8_t *full = (uint8_t *)(uint32_t)CALL(Mem_Alloc, sizeof(Layout));
        if (full) {
            CALL(ImageList_Construct, full);
            CALL(Vector_ConstructWithAlloc, full + 0x7c, &alloc_layout);
            FIELD(uint32_t, full, 0x00) = ADDR(Layout_Vtable);
        }
        CardArt_FullList = (Layout *)full;

        uint32_t mini = CALL(Mem_Alloc, sizeof(Layout));
        if (mini) mini = CALL(Layout_Construct, (Layout *)mini);
        CardArt_MiniList = (Layout *)mini;

        CALL(String_Construct, (uint8_t *)&path.string, STR(0x5eb89c, "Mege/card/list_card.txt"), &alloc_full);
        Layout *full_list = CardArt_FullList;
        VCALL(full_list, 0x00, path.word[0], path.word[1], path.word[2], path.word[3]);

        CALL(String_Construct, (uint8_t *)&path.string, STR(0x5eb884, "Mege/mini/list_card.txt"), &alloc_mini);
        Layout *mini_list = CardArt_MiniList;
        VCALL(mini_list, 0x00, path.word[0], path.word[1], path.word[2], path.word[3]);

        Surface *full_picture = (Surface *)(uint32_t)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(full_picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        Surface *mini_picture = (Surface *)(uint32_t)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(mini_picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(DeckCardInfo_Construct, self + 0xa0);
    CALL(Surface_Construct, self + 0x48c);
    CALL(DeckTable_Construct, self + 0x518);

    SharedRef *file_window = &FIELD(SharedRef, self, 0x1114);
    file_window->obj = 0;
    file_window->vtbl = ADDR(FileWindowRef_Vtable);
    file_window->prev = 0;
    file_window->next = 0;

    CALL(SharedRef_ConstructPanel, self + 0x1124, 0, 0);
    uint8_t *panel = self + 0x1124;
    CALL(Vector_ConstructWithAlloc, panel + 0x10, &alloc_mini);
    DialogList_Current = (uint32_t)panel;

    CALL(Button_Construct, self + 0x1148);

    screen->vtbl = ADDR(SideDeckScreen_Vtable);
    return (uint32_t *)self;
}

/* destroys each stored 16-byte object, frees their buffer, clears the container, and releases the shared reference */
GAME_FN(0x484570, THISCALL, void, WarningRef_DestructList, (uint8_t *self)) {
    SharedRef *ring = (SharedRef *)self;
    Vector *items = (Vector *)(self + 0x10);

    uint8_t *end = items->last;
    for (uint8_t *item = items->first; item != end; item += 0x10)
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0), item, 0);

    CALL(Mem_Free, items->first);
    items->first = NULL;
    items->last = NULL;
    items->end = NULL;

    ring->vtbl = ADDR(PanelRef_Vtable);
    SharedRef *next_ref = (SharedRef *)ring->next;
    if (next_ref) {
        if (next_ref == (SharedRef *)self) {
            uint8_t *owner = (uint8_t *)ring->obj;
            if (owner)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, owner, 0), 0), owner, 1);
        } else {
            next_ref->prev = ring->prev;
            ring->prev->next = ring->next;
        }
        ring->prev = NULL;
        ring->next = NULL;
    }
    ring->obj = NULL;
    ring->vtbl = ADDR(BaseRef_Vtable);
}

/* Constructs the network screen, its layout and name fields. */
GAME_FN(0x484620, THISCALL, uint32_t, LanScreen_Construct, (LanScreen *self)) {
    Screen *screen = (Screen *)self;
    Layout *pictures = &self->pictures;
    String *player_name = &self->player_name;
    String *host_name = &self->host_name;

    screen->unknown_08 = 0;
    screen->game = 0;
    screen->vtbl = ADDR(Screen_Vtable);

    CALL(AssetList_Construct, (AssetList *)pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;

    pictures->name.alloc = ORIG_STACK(uint8_t, 0x0f);
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    player_name->text = 0;
    player_name->alloc = ORIG_STACK(uint8_t, 0x0f);
    player_name->length = 0;
    player_name->room = 0;

    host_name->text = 0;
    host_name->alloc = ORIG_STACK(uint8_t, 0x0f);
    host_name->length = 0;
    host_name->room = 0;

    CALL(TextInput_Construct, &self->name_input);

    self->games.alloc = ORIG_STACK(uint8_t, 0x0f);
    self->games.first = 0;
    self->games.last = 0;
    self->games.end = 0;

    self->vtbl = ADDR(LanScreen_Vtable);
    return (uint32_t)(uintptr_t)self;
}

/* the ending screen: a screen with one Layout of pictures, built on an AssetList */
typedef struct EndingScreen EndingScreen;

struct EndingScreen {
    Screen screen;              /* 0x00 */
    Layout pictures;            /* 0x10  the AssetList base is constructed by AssetList_Construct */
};
_Static_assert(sizeof(EndingScreen) == 0x9c, "EndingScreen layout");
_Static_assert(offsetof(EndingScreen, pictures) == 0x10, "EndingScreen.pictures");

/* sets up the ending screen and zeroes its picture list and layout name */
GAME_FN(0x484720, THISCALL, EndingScreen *, EndingScreen_Construct, (EndingScreen *self)) {
    self->screen.unknown_08 = 0;
    self->screen.game = 0;
    self->screen.vtbl = ADDR(Screen_Vtable);

    CALL(AssetList_Construct, &self->pictures.list);

    uint8_t alloc = ORIG_STACK(uint8_t, 0xf);
    self->pictures.list.images.alloc = alloc;
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = alloc;
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;
    self->pictures.list.vtbl = ADDR(Layout_Vtable);
    self->screen.vtbl = ADDR(EndingScreen_Vtable);

    return self;
}

GAME_DELETE(0x4847c0, IntroScreen_Delete, IntroScreen_Destruct)

/* base screen constructor */
GAME_FN(0x4847e0, THISCALL, void *, Screen_Construct, (Screen *self)) {
    self->unknown_08 = 0;
    self->game = 0;
    self->vtbl = ADDR(Screen_Vtable);
    return self;
}

GAME_DELETE(0x484800, MovieScreen_Delete, MovieScreen_Destruct)
GAME_DELETE(0x484820, TitleScreen_Delete, TitleScreen_Destruct)
GAME_DELETE(0x484980, ResultScreen_Delete, ResultScreen_Destruct)
GAME_DELETE(0x4849a0, BustUpScreen_Delete, BustUpScreen_Destruct)
GAME_DELETE(0x4849c0, JankenScreen_Delete, JankenScreen_Destruct)
GAME_DELETE(0x4849e0, TrunkScreen_Delete, TrunkScreen_Destruct)
GAME_DELETE(0x484a00, DeckEdit_Delete, DeckEdit_Destruct)
GAME_DELETE(0x484a20, TutorialMenu_Delete, TutorialMenu_Destruct)

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Name(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* lets go of the balloon's text layout and pictures, then the screen object */
GAME_FN(0x484a40, THISCALL, uint32_t, Balloon_Destruct, (Balloon *self)) {
    TextLayoutRef *text_layout = (TextLayoutRef *)self->text_layout;
    SharedRef *layout = &text_layout->layout;

    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if (layout->next) {
        if (layout->next == layout) {
            if (layout->obj)
                VCALL(layout->obj, 0, 1);
        } else {
            layout->next->prev = layout->prev;
            layout->prev->next = layout->next;
        }
        layout->prev = NULL;
        layout->next = NULL;
    }
    layout->obj = NULL;
    layout->vtbl = ADDR(BaseRef_Vtable);
    text_layout->vtbl = ADDR(TextLayoutRef_BaseVtable);

    Layout *pictures = &self->pictures;
    Release_Name((uint32_t)pictures->name.text);
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);

    /* the pictures vector: erases nothing, then destroys what is there */
    Vector *images = &pictures->list.images;
    uint32_t first = FIELD(uint32_t, images, 0x4);
    uint32_t end = FIELD(uint32_t, images, 0x8);
    uint32_t last = CALL(Vector8_MoveObjects, end, end, first);
    CALL_THIS(AT_OwnVec_DestroyRange, images, last, FIELD(uint32_t, images, 0x8));
    FIELD(uint32_t, images, 0x8) = last;
    for (uint8_t *image = FIELD(uint8_t *, images, 0x4); image != (uint8_t *)last; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, FIELD(uint32_t, images, 0x4));
    FIELD(uint32_t, images, 0x4) = 0;
    FIELD(uint32_t, images, 0x8) = 0;
    FIELD(uint32_t, images, 0xc) = 0;
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* destructor: release the layout's file name, empty the picture list and destroy the screen object */
GAME_FN(0x484bb0, THISCALL, uint32_t, TutorialBustUp_Destruct, (TutorialBustUp *self)) {
    Layout *pictures = &self->pictures;
    String *name = &pictures->name;
    uint32_t text = (uint32_t)(uintptr_t)name->text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t refcount = *users;
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(refcount - 1);
        }
    }
    name->text = 0;
    name->length = 0;
    name->room = 0;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* slot 0x14: give back every picture the list still holds */
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);

    Vector *images = &pictures->list.images;
    uint8_t *first = (uint8_t *)(uintptr_t)images->first;
    uint8_t *last = (uint8_t *)(uintptr_t)images->last;
    for (uint8_t *picture = first; picture != last; picture += 8) {
        CALL(OwnedPtr_Delete, picture, 0);
    }
    images->last = (uint8_t *)(uintptr_t)first;
    uint8_t *leftover = (uint8_t *)(uintptr_t)images->first;
    for (; leftover != first; leftover += 8) {
        CALL(OwnedPtr_Delete, leftover, 0);
    }
    uint8_t *array = (uint8_t *)(uintptr_t)images->first;
    CALL(Mem_Free, array);
    images->first = 0;
    images->last = 0;
    images->end = 0;
    CALL(AssetList_Destruct, (AssetList *)pictures);
    return CALL(ScreenObject_Destruct, self);
}

GAME_DELETE(0x484cd0, SideDeckScreen_Delete, SideDeckScreen_Destruct)
GAME_DELETE(0x484cf0, LanScreen_Delete, LanScreen_Destruct)
GAME_DELETE(0x484d10, EndingScreen_Delete, EndingScreen_Destruct)

/* destructor: releases the refcounted layout name, tears down the embedded image list, restores the base vtable */
GAME_FN(0x484d30, THISCALL, void, IntroScreen_Destruct, (IntroScreen *self)) {
    ImageList *list = &self->pictures.list;
    char *text = self->pictures.name.text;

    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->pictures.name);
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);
    CALL(OwnVec_Erase, &list->images, list->images.first, list->images.last);
    CALL(OwnVec_Clear, &list->images);
    CALL(AssetList_Destruct, list);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}

/* destructor: lets go of the movie and restores the base vtable */
GAME_FN(0x484e00, THISCALL, void, MovieScreen_Destruct, (MovieScreen *self)) {
    CALL(MovieRef_Destruct, &self->movie);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}

/* lets a SharedRef go: removes it from its ring, deleting the object when it was the only holder */
static void SharedRef_Destruct(SharedRef *ref, uint32_t vtable)
{
    ref->vtbl = vtable;
    SharedRef *next = ref->next;
    if (next) {
        if (next == ref) {
            if (ref->obj)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref->obj, 0), 0), ref->obj, 1);
        } else {
            next->prev = ref->prev;
            ((SharedRef *)ref->prev)->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* frees a layout's name and its pictures, then tears down the image list */
static void Layout_Destruct(Layout *layout)
{
    CALL(String_Tidy, &layout->name, 1);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &layout->list.images);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x484e50, THISCALL, void, TitleScreen_Destruct, (TitleScreen *self)) {
    SharedRef_Destruct(&self->message_box, ADDR(MessageBoxRef_Vtable));
    SharedRef_Destruct(&self->file_window, ADDR(FileWindowRef_Vtable));
    self->volume.vtbl = ADDR(Control_Vtable);
    self->volume.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->volume.game);
    self->volume.game.vtbl = ADDR(BaseRef_Vtable);
    Layout_Destruct(&self->options);
    Layout_Destruct(&self->pictures);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}

/* unhooks a shared ref from its ring, deleting the object when this ref is alone on it, and resets it to the base vtable */
static void SharedRef_Drop(SharedRef *ref, uint32_t vtable) {
    ref->vtbl = vtable;
    if (ref->next) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* destructor: drops the shared refs, tears down the pictures and screen object, clears the screen list */
GAME_FN(0x485020, THISCALL, void, ResultScreen_Destruct, (uint32_t *self)) {
    SharedRef_Drop((SharedRef *)(self + 0x3c), ADDR(FileWindowRef_Vtable));    /* the file window ref at 0xf0 */
    SharedRef_Drop((SharedRef *)(self + 0x38), ADDR(MessageBoxRef_Vtable));    /* the message box ref at 0xe0 */
    SharedRef_Drop((SharedRef *)(self + 0x34), ADDR(QuestionWindowRef_Vtable));                      /* the third ref at 0xd0 */

    uint32_t *screen = self + 0xb;      /* the screen object at 0x2c */
    uint32_t *pictures = screen + 6;    /* the pictures list at 0x44 */
    CALL(String_Tidy, (uint32_t)(pictures + 0x1f), 1);    /* its file name string */
    pictures[0] = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, (uint32_t)pictures);
    CALL(OwnVec_Clear, (uint32_t)(pictures + 0x17));
    CALL(AssetList_Destruct, (uint32_t)pictures);
    CALL(ScreenObject_Destruct, (uint32_t)screen);

    uint32_t *list = self + 6;          /* the screen list object at 0x18 */
    list[0] = ADDR(ObjectList_Vtable);
    uint32_t *key = list;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), (uint32_t)&key);
    uint32_t *first = list ? list + 1 : 0;
    CALL_THIS(AT_Vector_DestroyRefs, (uint32_t)first, first[1], first[2]);
    CALL(Mem_Free, first[1]);
    first[1] = 0;
    first[2] = 0;
    first[3] = 0;
    self[0] = ADDR(Screen_BaseVtable);
}

/* destructor body: takes this screen's list object out of the global screen map, destroys the
 * 16-byte entries of its embedded vector, frees the vector and resets the base vtable */
GAME_FN(0x485200, THISCALL, uint32_t, BustUpScreen_Destruct, (uint32_t *self)) {
    struct {                /* the original's frame block, kept as one struct so the layout stays */
        uint32_t key;
        int32_t count;
        uint32_t saved_self;
        uint32_t saved_list;
        uint32_t upper_it;
        uint32_t lower_it;
        uint32_t erase_it;
    } f;
    uint32_t *list = self + 4;
    uint32_t *upper, *lower;
    uint32_t first, last;
    uint32_t *vector;
    uint32_t *element, *end;
    uint32_t freed;

    f.saved_self = (uint32_t)self;
    f.saved_list = (uint32_t)list;
    list[0] = ADDR(ObjectList_Vtable);
    f.key = (uint32_t)list;
    upper = (uint32_t *)CALL(DwordMap_FindUpper, ADDR(ObjectList_Set), &f.upper_it, (uint32_t)&f.key);
    lower = (uint32_t *)CALL(DwordMap_FindLower, ADDR(ObjectList_Set), &f.lower_it, (uint32_t)&f.key);
    last = *upper;
    first = *lower;
    f.count = 0;
    CALL(DwordMap_Distance, first, last, &f.count, f.lower_it);
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), &f.erase_it, first, last);
    if (list == 0) {
        vector = 0;
    } else {
        vector = list + 1;
    }
    end = (uint32_t *)vector[2];
    for (element = (uint32_t *)vector[1]; element != end; element += 4) {
        CALL_THIS(*(uint32_t *)*element, element, 0);
    }
    freed = CALL(Mem_Free, vector[1]);
    vector[1] = 0;
    vector[2] = 0;
    vector[3] = 0;
    *(uint32_t *)f.saved_self = ADDR(Screen_BaseVtable);
    return freed;
}

/* destructor: destroys the member array at +0x104, releases the refcounted buffer at +0x90, then runs the base-class destructors */
GAME_FN(0x4852f0, THISCALL, uint32_t, JankenScreen_Destruct, (uint8_t *self)) {
    uint8_t *layout = self + 0x10;
    uint8_t *name;
    uint32_t result;
    CALL(Array_DestructEach, (uint32_t)(self + 0x104), 0xdc, 2, AT_TextSprite_Destruct);
    name = FIELD(uint8_t *, self, 0x90);
    if (name != NULL) {
        uint8_t users = name[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(name - 1));
        } else {
            name[-1] = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, layout, 0x80) = 0;
    FIELD(uint32_t, layout, 0x84) = 0;
    FIELD(uint32_t, layout, 0x88) = 0;
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);
    {
        uint32_t first = FIELD(uint32_t, layout, 0x60);
        uint32_t last = FIELD(uint32_t, layout, 0x64);
        CALL(OwnVec_Erase, layout + 0x5c, first, last);
    }
    CALL(OwnVec_Clear, layout + 0x5c);
    result = CALL(AssetList_Destruct, layout);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
    return result;
}

/* destructor: tears down all sub-objects in the multi-base class, releases referenced globals, sets final vtable */
GAME_FN(0x4853d0, THISCALL, void, TrunkScreen_Destruct, (uint8_t *self)) {
    OwnedArray *entries = (OwnedArray *)(self + 0x444);
    Layout *card_list = (Layout *)(self + 0x37c);
    NumberFont *font = (NumberFont *)(self + 0x370);
    uint8_t *card_info = self + 0x14;
    uint8_t *control = card_info + 0x26c;
    Layout *control_pictures = (Layout *)(control + 0x64);
    Layout *details = (Layout *)(card_info + 0x1e0);

    entries->vtbl = ADDR(IntArray_Vtable);
    if (entries->data != NULL && entries->owns != 0) {
        CALL(Mem_Free, entries->data);
        entries->owns = 0;
    }
    entries->data = NULL;

    CALL(String_Tidy, &card_list->name, 1);
    card_list->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), card_list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &card_list->list.images);
    CALL(OwnVec_Clear, &card_list->list.images);
    CALL(AssetList_Destruct, card_list);

    font->vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }

    CALL(Layout_Destruct, control_pictures);
    *(uint32_t *)control = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, control + 4);
    CALL(String_Tidy, &details->name, 1);
    CALL(ImageList_Destruct, details);
    CALL(CardInfo_Destruct, card_info);
    *(uint32_t *)(self + 0x10) = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}

/* lets go of every subobject, and drops the shared card art when this was its last user */
GAME_FN(0x485580, THISCALL, void, DeckEdit_Destruct, (uint8_t *self)) {
    CALL(Vector_DestroyAll, self + 0x61e4);
    FIELD(uint32_t, self, 0x61d4) = ADDR(PanelRef_Vtable);
    CALL(SharedRef_Release, self + 0x61d4);
    FIELD(uint32_t, self, 0x61d4) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x61a4) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x61a4);
    FIELD(uint32_t, self, 0x61a4) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x6118);
    CALL(ScreenObject_Destruct, self + 0x6108);

    FIELD(uint32_t, self, 0x60dc) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x60dc);
    FIELD(uint32_t, self, 0x60dc) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x6050);
    CALL(ScreenObject_Destruct, self + 0x6040);

    FIELD(uint32_t, self, 0x6014) = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, self + 0x6014);
    FIELD(uint32_t, self, 0x6014) = ADDR(BaseRef_Vtable);
    CALL(Layout_Destruct, self + 0x5f88);
    CALL(ScreenObject_Destruct, self + 0x5f78);

    FIELD(uint32_t, self, 0x5f68) = ADDR(FileWindowRef_Vtable);
    CALL(SharedRef_Release, self + 0x5f68);
    FIELD(uint32_t, self, 0x5f68) = ADDR(BaseRef_Vtable);

    FIELD(uint32_t, self, 0x536c) = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, self + 0x5f4c);
    CALL(DashRect_Destruct, self + 0x5de8);
    CALL(Vector_DestroyAll, self + 0x5dd4);
    CALL(SharedRef_DestructSideBalance, self + 0x5dc4);
    CALL(SharedRef_DestructPanel, self + 0x5db4);

    CALL(Array_DestructEach, self + 0x5cd0, 0x18, 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, self + 0x5c60, 0x1c, 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, self + 0x5578, 0xd8, 8, AT_Label_Destruct);

    CALL(Layout_Destruct, self + 0x5480);

    CALL(Array_DestructEach, self + 0x541c, 0x10, 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, self + 0x53dc, 0x10, 4, AT_Vector_DestroyAll);

    CALL(SharedRef_DestructTile, self + 0x53cc);
    CALL(Array_DestructEach, self + 0x538c, 0x10, 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, self + 0x52dc);
    CALL(Surface_Destruct, self + 0x5254);
    CALL(TrunkPanel_Destruct, self + 0x48c);
    CALL(DetailBar_Destruct, self + 0x39c);
    CALL(Surface_Destruct, self + 0x31c);
    CALL(Layout_Destruct, self + 0x290);
    CALL(CardInfo_Destruct, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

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

    CALL(Layout_Destruct, self + 0x10);
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}

GAME_FN(0x4858d0, THISCALL, uint32_t, TutorialMenu_Destruct, (TutorialMenu *self))
{
    uint8_t *text = self->unknown_220.first;
    if (text != NULL) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    self->unknown_220.first = NULL;
    self->unknown_220.last = NULL;
    self->unknown_220.end = NULL;

    Layout *bust_pictures = &self->bust_up.pictures;
    CALL(String_Tidy, &bust_pictures->name, 1);
    bust_pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), bust_pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &bust_pictures->list.images);
    CALL(OwnVec_Clear, &bust_pictures->list.images);
    CALL(AssetList_Destruct, &bust_pictures->list);
    CALL(ScreenObject_Destruct, &self->bust_up.object);

    uint32_t *text_layout = (uint32_t *)self->balloon.text_layout;
    SharedRef *ref = (SharedRef *)(text_layout + 1);
    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
    text_layout[0] = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &self->balloon.pictures.name, 1);
    CALL(ImageList_Destruct, &self->balloon.pictures.list);
    CALL(ScreenObject_Destruct, &self->balloon);

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    uint32_t result = CALL(AssetList_Destruct, &self->pictures.list);

    self->screen.vtbl = ADDR(Screen_BaseVtable);
    return result;
}

/* lets go of a shared reference and leaves it behind as an empty BaseRef */
static void ReleaseRef(SharedRef *ref, uint32_t owner_vtable)
{
    ref->vtbl = owner_vtable;
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* destroys the side deck screen: its deck table, dialogs, and the shared card art if it was the last user */
GAME_FN(0x485a70, THISCALL, void, SideDeckScreen_Destruct, (uint8_t *self)) {
    DeckTable *table = (DeckTable *)(self + 0x518);
    Layout *pictures = (Layout *)(self + 0x10);

    SharedRef *input = (SharedRef *)(self + 0x11e4);
    input->vtbl = ADDR(InputRef_Vtable);
    CALL(SharedRef_Unlink, input);
    input->vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, self + 0x11d4, 1);
    CALL(ImageList_Destruct, self + 0x1158);
    CALL(ScreenObject_Destruct, self + 0x1148);

    CALL(Vector_DestroyAll, self + 0x1134);
    ReleaseRef((SharedRef *)(self + 0x1124), ADDR(PanelRef_Vtable));
    ReleaseRef((SharedRef *)(self + 0x1114), ADDR(FileWindowRef_Vtable));

    table->vtbl = ADDR(DeckTable_Vtable);
    CALL(Vector_DestroyAll, &table->flying);
    CALL(DashRect_Destruct, &table->select_box.outline);
    CALL(Vector_DestroyAll, &table->badges);

    ReleaseRef(&table->side_counter, ADDR(SideBalanceRef_Vtable));
    CALL(SharedRef_DestructPanel, &table->dialog);

    CALL(Array_DestructEach, (uint32_t)table->undo.steps, sizeof(UndoStep), 9, AT_Vector_FreeEntries);
    CALL(Array_DestructEach, (uint32_t)table->type_ahead, sizeof(TypeAhead), 4, AT_NamedEntry_Destruct);
    CALL(Array_DestructEach, (uint32_t)table->counts, sizeof(Label), 8, AT_Label_Destruct);

    CALL(Layout_Destruct, &table->pictures);
    CALL(Array_DestructEach, (uint32_t)table->shown, sizeof(SharedRef), 4, AT_Vector_DestroyAll);
    CALL(Array_DestructEach, (uint32_t)table->all, sizeof(SharedRef), 4, AT_Vector_DestroyAll);
    CALL(SharedRef_DestructTile, &table->trunk_card);
    CALL(Array_DestructEach, (uint32_t)table->rows, sizeof(SharedRef), 4, AT_Vector_DestroyAll);

    CALL(Surface_Destruct, self + 0x48c);

    CALL(Layout_Destruct, self + 0x400);
    CALL(Control_Destruct, self + 0x39c);
    CALL(Surface_Destruct, self + 0x31c);
    CALL(Layout_Destruct, self + 0x290);
    CALL(CardInfo_Destruct, self + 0xa0);

    FIELD(uint32_t, self, 0x9c) = ADDR(CardArt_Vtable);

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

    CALL(String_Tidy, &pictures->name, 1);
    CALL(ImageList_Destruct, &pictures->list);
    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}

/* frees the games on the network list and everything else the screen holds, then installs the base Screen vtable */
static void ReleaseRefStr(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

GAME_FN(0x485d60, THISCALL, void, LanScreen_Destruct, (LanScreen *screen)) {
    Vector *games = &screen->games;
    uint32_t entry = (uint32_t)games->first;
    uint32_t end = (uint32_t)games->last;
    while (entry != end) {
        uint32_t vtbl = *(uint32_t *)entry;
        CALL_THIS(*(uint32_t *)vtbl, entry, 0);
        entry += 0x10;
    }
    CALL(Mem_Free, games->first);
    games->first = NULL;
    games->last = NULL;
    games->end = NULL;

    CALL(Pad_Destruct, &FIELD(Pad, screen, 0x9d8));
    CALL(DirectKeyboard_Destruct, &FIELD(DirectKeyboard, screen, 0x7c4));
    CALL(KeyBindings_Destruct, (uint8_t *)screen + 0x1f8);

    FIELD(Surface, screen, 0x11c).vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x30;
    CALL(Font_Destruct, (uint8_t *)screen + 0x19c);
    CALL(Surface_Destruct, &FIELD(Surface, screen, 0x11c));
    CALL(Vector_Free, &FIELD(Vector, screen, 0x10c));
    CALL(String_Tidy, &FIELD(String, screen, 0xf4), 1);

    ReleaseRefStr((uint32_t)screen->host_name.text);
    String_Reset(&screen->host_name);
    ReleaseRefStr((uint32_t)screen->player_name.text);
    String_Reset(&screen->player_name);

    CALL(String_Tidy, &screen->pictures.name, 1);
    screen->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &screen->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &screen->pictures.list.images);
    CALL(OwnVec_Clear, &screen->pictures.list.images);
    CALL(AssetList_Destruct, &screen->pictures.list);
    screen->vtbl = ADDR(Screen_BaseVtable);
}

/* destructor of the ending screen: releases the layout's name string, empties the picture list and falls back to the plain screen vtable */
GAME_FN(0x485f30, THISCALL, void, EndingScreen_Destruct, (uint8_t *self)) {
    Layout *pictures = (Layout *)(self + 0x10);
    char *text = pictures->name.text;

    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    OwnedPtr *last = (OwnedPtr *)pictures->list.images.last;
    OwnedPtr *first = (OwnedPtr *)pictures->list.images.first;
    CALL(OwnVec_Erase, &pictures->list.images, first, last);

    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, &pictures->list);

    ((Screen *)self)->vtbl = ADDR(Screen_BaseVtable);
}
