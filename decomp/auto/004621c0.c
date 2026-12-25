#include "../types/asset_list.h"
#include "../types/panel.h"
#include "../pictures.h"
#include "../types/surface.h"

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
