/* Deck editor's sort order window */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../types/panel.h"
#include "../pictures.h"

/* the three calls are helpers of their own so that they share stack room as they did */
static void Limit_Number(Layout *pictures, int32_t *number) {
    VCALL(pictures->list.ref.obj, 0, number);
}

static void Load_Picture(Layout *pictures, int32_t number) {
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
}

/* loads picture *number, marks it as just used and asks for its size */
static void Get_PictureSize(Layout *pictures, int32_t *number, int32_t *width, int32_t *height) {
    Limit_Number(pictures, number);
    Load_Picture(pictures, *number);
    int32_t *ages = FIELD(int32_t *, pictures, 0x28);
    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    ages[*number] = 0;
    Surface *picture = (Surface *)images[*number].ptr;
    VCALL(picture, SURFACE_GET_SIZE, width, height);
}

/* constructs the deck editor's sort window with its seven buttons, centred on x and y */
GAME_FN(0x4621c0, THISCALL, uint32_t *, SortPanel_Construct, (SortPanel *self, uint32_t mouse, int32_t x, int32_t y))
{
    int32_t number = mouse;
    int32_t center_x = x, center_y = y;
    int32_t width, height;
    uint32_t file[4], folder[4], path[4];

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, self->buttons, sizeof(Button), 7, AT_Button_Construct, AT_Button_Destruct);

    self->panel.base.vtbl = ADDR(SortPanel_Vtable);
    self->panel.mouse = number;

    {
        uint8_t alloc = ORIG_STACK(uint8_t, 0x13);
        uint32_t name = CALL(String_Construct, file, STR(0x5ec3ac, "deck_c/filter.txt"), &number);
        uint32_t directory = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc);

        CALL(String_Concat, path, directory, name);
        VCALL(&self->panel.pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
        CALL(String_Tidy, folder, 1);
        CALL(String_Tidy, file, 1);
    }

    self->panel.base.layer = 3001;

    for (int32_t i = 0; i < 7; i++) {
        uint32_t mouse_object = CALL(Panel_GetMouse, self);
        uint32_t input[4];
        SharedRef *ref = (SharedRef *)input;

        number = (int32_t)input;
        ref->obj = (void *)mouse_object;
        ref->vtbl = ADDR(InputRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;

        uint32_t name = SortPanel_ButtonFiles[self->panel.page * 7 + i];
        Button *button = &self->buttons[i];
        CALL(Button_Load, button, name, input[0], input[1], input[2], input[3]);
        button->active = 0;
        button->draw_mode = 1;
    }

    self->unknown_66c = -1;
    self->chosen = -1;

    number = self->panel.page;
    Get_PictureSize(&self->panel.pictures, &number, &width, &height);
    self->panel.x = center_x - width / 2;
    self->panel.y = center_y - height / 2;

    CALL(SortPanel_BuildButtons, self);
    self->panel.progress = 0;
    self->panel.state = PANEL_OPENING;

    /* the pointer glides to the first button */
    number = 0;
    Get_PictureSize(&self->buttons[0].pictures, &number, &center_x, &center_y);
    {
        int32_t target_x = self->buttons[0].x + center_x / 2;
        int32_t target_y = self->buttons[0].y + center_y / 2;
        CALL(PointerGlide_Start, Pointer_Object, target_x, target_y);
    }

    return (uint32_t *)self;
}

GAME_DELETE(0x4625a0, SortPanel_Delete, SortPanel_Destruct)

/* destructor: the sort buttons, then what Panel and its Layout own */
GAME_FN(0x4625c0, THISCALL, uint32_t, SortPanel_Destruct, (SortPanel *self)) {
    CALL(Array_DestructEach, self->buttons, sizeof(Button), 7, AT_Button_Destruct);

    Vector *buttons = &self->panel.buttons;
    SharedRef *ref = (SharedRef *)buttons->first;
    SharedRef *end = (SharedRef *)buttons->last;
    for (; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, buttons->first);
    buttons->first = NULL;
    buttons->last = NULL;
    buttons->end = NULL;

    Layout *pictures = &self->panel.pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t *images = (uint32_t *)&pictures->list.images;
    uint32_t moved = CALL(Vector8_MoveObjects, images[2], images[2], images[1]);
    uint32_t old_end = images[2];
    CALL(OwnVec_DestroyRange, moved, old_end);
    images[2] = moved;

    for (uint32_t image = images[1]; image != moved; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);

    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* clears the old button range and rebuilds the deck filter buttons for the current category */
GAME_FN(0x462730, THISCALL, void, SortPanel_BuildButtons, (SortPanel *self))
{
    uint8_t *begin = self->panel.buttons.first;
    uint8_t *end = self->panel.buttons.last;

    CALL(Vector_DestroyRefs, begin, end);
    self->panel.buttons.last = begin;

    for (int32_t i = 0; i < SortPanel_ButtonCounts[self->panel.page]; i++) {
        Button *button = &self->buttons[i];
        uint32_t mouse = CALL(Panel_GetMouse, self);

        uint32_t file = SortPanel_ButtonFiles[self->panel.page * 7 + i];
        CALL(Button_Load, button, file, ADDR(InputRef_Vtable), mouse, 0, 0);

        int32_t px = SortPanel_ButtonPositions[(self->panel.page * 7 + i) * 2] + self->panel.x;
        int32_t py = SortPanel_ButtonPositions[(self->panel.page * 7 + i) * 2 + 1] + self->panel.y;
        VCALL(button, BUTTON_SET_POS, px, py);

        ((ScreenObject *)button)->layer = 0xbba;
        button->enabled = 1;
        CALL(Panel_AddButton, self, button);
    }

    self->chosen = -1;
}

/* follows the panel, closes it or takes a sort button's click while it is open, then moves the pointer by keys */
GAME_FN(0x462860, THISCALL, uint32_t, SortPanel_Update, (SortPanel *self)) {
    uint32_t x = 0, y = 0;
    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    int32_t state = self->panel.state;
    self->panel.x = x;

    if (state == PANEL_OPEN) {
        Game *game = (Game *)Game_Instance;
        uint32_t close = (uint8_t)CALL(Keys_IsPressed, game->keys, KEY_CANCEL) != 0;
        if (!close) {
            close = (uint8_t)VCALL(self->panel.mouse, MOUSE_IS_PRESSED1) != 0;
        }
        if (close) {
            if (!self->panel.unknown_c8 && !(uint8_t)VCALL(self, PANEL_IS_ANIMATING)) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        uint32_t page = self->panel.page;
        for (int32_t i = 0; i < SortPanel_ButtonCounts[page]; i++) {
            Button *button = &self->buttons[i];
            const int32_t *spot = &SortPanel_ButtonPositions[(page * 7 + i) * 2];
            VCALL(button, BUTTON_SET_POS, spot[0] + self->panel.x, spot[1] + self->panel.y);
            VCALL(button, BUTTON_UPDATE);
            page = self->panel.page;
        }

        page = self->panel.page;
        int32_t count = SortPanel_ButtonCounts[page];
        for (int32_t i = 0; i < count; i++) {
            if (self->buttons[i].clicked) {
                FIELD(uint32_t, self, 0x668 + page * 4) = i;
                self->panel.progress = 0;
                self->panel.state = PANEL_SWITCHING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                CALL(Sound_Play, 0x10000001, 0);
                break;
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_DOWN)) {
        CALL(Panel_PointAtNextButton, self);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
        CALL(Panel_PointAtNextButton, self);
    }
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_UP)) {
        CALL(Panel_PointAtPrevButton, self);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
        CALL(Panel_PointAtPrevButton, self);
    }

    CALL(Panel_Update, self);
    return CALL(DeckTable_ApplySort, DeckTable_Current);
}

/* the slots of the original stack frame that Draw and its callees pass around */
typedef struct SortPanelDrawFrame {
    uint32_t scratch;   /* 0x10  the page goes in, the picture index comes back */
    int32_t alpha;      /* 0x14 */
    int32_t offset_x;   /* 0x18 */
    int32_t offset_y;   /* 0x1c */
    int32_t size;       /* 0x20 */
    int32_t spare_24;
    int32_t rect;       /* 0x28 */
} SortPanelDrawFrame;

/* Asks the layout's shared object which picture belongs to the panel's page, tells the
 * layout to show that one and returns the picture. scratch is a slot of the original
 * stack frame, so it is read again after each call because those calls may change it. */
static void *SortPanel_SelectedPicture(SortPanel *self, uint32_t *scratch)
{
    *scratch = self->panel.page;
    void *shared = self->panel.pictures.list.ref.obj;
    VCALL(shared, 0x00, scratch);

    uint32_t index = *scratch;
    VCALL(&self->panel.pictures, 0x08, index, 0xffffffff);

    index = *scratch;
    FIELD(uint32_t *, self, 0x38)[index] = 0;

    OwnedPtr *images = (OwnedPtr *)self->panel.pictures.list.images.first;
    return images[index].ptr;
}

/* draws the page's picture while the panel moves, and the buttons once it is open */
GAME_FN(0x462a60, THISCALL, void, SortPanel_Draw, (SortPanel *self, void *target)) {
    if (self->panel.page == 2) {
        return;
    }

    SortPanelDrawFrame *frame = (SortPanelDrawFrame *)(guest_frame() + 0x10);
    CALL(Panel_GetOpeningRect, self, &frame->offset_x, &frame->rect, &frame->size, &frame->alpha);

    void *picture = SortPanel_SelectedPicture(self, &frame->scratch);
    VCALL(picture, 0x70, 0xbff00);

    int32_t state = self->panel.state;
    if (state == PANEL_OPENING || state == PANEL_SWITCHING || state == PANEL_CLOSING) {
        picture = SortPanel_SelectedPicture(self, &frame->scratch);
        int32_t x = self->panel.x + frame->offset_x;
        int32_t y = self->panel.y + frame->offset_y;

        VCALL(target, 0x10, picture, x, y, frame->alpha, &frame->rect, &frame->size, 0);
    } else if (state == PANEL_OPEN) {
        picture = SortPanel_SelectedPicture(self, &frame->scratch);
        VCALL(target, 0x08, picture, self->panel.x, self->panel.y, 0, 0, 0);

        for (int32_t i = 0; i < SortPanel_ButtonCounts[self->panel.page]; i++) {
            VCALL(&self->buttons[i], BUTTON_DRAW, target);
        }
    }
}

/* advances the page (clamped to 2); while it is still below 1, builds the buttons and starts opening */
GAME_FN(0x462c30, THISCALL, uint32_t, SortPanel_NextPage, (SortPanel *self)) {
    int32_t page = self->panel.page + 1;
    if (page >= 2) {
        page = 2;
    }
    self->panel.page = page;

    if (page < 1) {
        uint32_t result = CALL(SortPanel_BuildButtons, self);
        self->panel.progress = 0;
        self->panel.state = PANEL_OPENING;
        return result;
    }
    return (uint32_t)page;
}
