#include "../types/asset_list.h"
#include "../types/list_screen.h"
#include "../pictures.h"

/* has the list load picture number *slot and returns it */
static Surface *LoadPicture(Layout *pictures, uint32_t *slot)
{
    VCALL(pictures->list.ref.obj, ASSETLIST_LOAD_FROM_FILE, slot);
    uint32_t number = *slot;
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    ((int32_t *)((AssetList *)pictures)->age.data)[number] = 0;
    return (Surface *)((OwnedPtr *)pictures->list.images.first)[number].ptr;
}

/* the first row the scroll bar shows */
static int32_t ScrollTop(ListScreen *self)
{
    return VCALL(self->scroll, 0x2c);
}

static Surface *ListText(ListScreen *self)
{
    return (Surface *)VCALL(&self->list_text, 8);
}

/* draws an arrow level with the chosen row */
static void DrawArrow(ListScreen *self, Surface *target, Surface *picture, int32_t x, struct rect *part)
{
    uint32_t *vtable = FIELD(uint32_t *, target, 0);    /* read before the scroll bar is asked */
    int32_t top = ScrollTop(self);
    int32_t y = (self->chosen_row - top) * 17 + 75;
    CALL_THIS(vtable[SURFACE_COPY_KEYED / 4], target, picture, x, y, part, 0, 0);
}

/* redraws the file list rows, the arrows beside the chosen row, the name box and the two buttons */
GAME_FN(0x472ca0, THISCALL, uint32_t, ListScreen_DrawContents, (ListScreen *self, Surface *target)) {
    Layout *pictures = &self->panel.pictures;
    uint32_t height = 0;
    uint32_t slot = 0;
    uint32_t width = 0;     /* also the number of the background picture */

    Surface *background = LoadPicture(pictures, &width);
    VCALL(target, SURFACE_DRAW, background, 0, 0, 0, 0, 0);
    VCALL(self->scroll, CONTROL_DRAW, target);

    Surface *text = ListText(self);
    struct rect shown;
    shown.left = text->clip_left;
    shown.top = text->clip_top;
    shown.right = text->clip_right;
    shown.bottom = text->clip_bottom;
    shown.top = ScrollTop(self) * 17;
    if (shown.bottom >= shown.top + 102)
        shown.bottom = shown.top + 102;
    if (shown.right >= 0xe4)
        shown.right = 0xe4;
    uint32_t *vtable = FIELD(uint32_t *, target, 0);    /* read before ListText is called */
    Surface *list = ListText(self);
    CALL_THIS(vtable[0x4c / 4], target, list, 0x3c, 0x4c, &shown, 0, 0);

    if (self->chosen_row != -1) {
        int32_t top = ScrollTop(self);
        if (self->chosen_row - top >= 0) {
            int32_t row = self->chosen_row;
            top = ScrollTop(self);
            if (row - top < 6) {
                int32_t name_width = ((int32_t *)self->widths.first)[row];

                slot = 1;
                Surface *arrows = LoadPicture(pictures, &slot);
                VCALL(arrows, SURFACE_GET_SIZE, &width, &height);
                int32_t half = (int32_t)width / 2;
                struct rect left = {0, 0, half, height};
                struct rect right = {half, 0, width, height};

                uint32_t wanted = 1 + (self->focus != 0);
                slot = wanted;
                Surface *picture = LoadPicture(pictures, &slot);
                DrawArrow(self, target, picture, 57 - half, &left);

                if (name_width <= 230) {
                    slot = wanted;
                    picture = LoadPicture(pictures, &slot);
                    DrawArrow(self, target, picture, name_width + 61, &right);
                }
            }
        }
    }

    self->name.x = 60;
    self->name.y = 191;
    self->name.width = 409;
    self->name.height = 205;
    CALL(TextInput_Draw, &self->name, target);

    VCALL(&self->ok, BUTTON_DRAW, target);
    return VCALL(&self->cancel, BUTTON_DRAW, target);
}
