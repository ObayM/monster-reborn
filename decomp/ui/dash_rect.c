/* Rectangle of moving dashes */
#include "../types/asset_list.h"
#include "../types/dash_rect.h"
#include "../pictures.h"

/* the slots of our own frame */
typedef struct ConstructFrame {
    uint8_t unused[0x12];
    uint8_t line_alloc;       /* 0x12  the empty allocators of the two strings */
    uint8_t folder_alloc;     /* 0x13 */
    uint32_t slot;            /* 0x14  kept values first, then the picture's number */
    DashRect *self;           /* 0x18 */
    uint32_t *path;           /* 0x1c */
    String folder;            /* 0x20 */
    String line;              /* 0x30 */
} ConstructFrame;

/* A rectangle drawn with moving dashes. */
GAME_FN(0x4771a0, THISCALL, uint8_t *, DashRect_Construct, (DashRect *self)) {
    uint32_t path[4];
    ConstructFrame *frame = (ConstructFrame *)guest_frame();
    Layout *pictures = &self->pictures;
    Surface *surface = &self->surface;

    frame->line_alloc = ORIG_STACK(uint8_t, 0x12);
    frame->folder_alloc = ORIG_STACK(uint8_t, 0x13);
    frame->self = self;

    CALL(ScreenObject_Construct, self, 1);

    frame->slot = (uint32_t)pictures;
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = frame->line_alloc;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, surface);

    self->phase = 0;
    self->animated = 1;
    self->base.vtbl = ADDR(DashRect_Vtable);
    self->self = (uint32_t)self;

    frame->slot = CALL(String_Construct, &frame->line, STR(0x5ec67c, "deck_c/line.txt"), &frame->line_alloc);
    uint32_t folder = CALL(String_Construct, &frame->folder, STR(0x5eb5e0, "Mege/y/"), &frame->folder_alloc);
    frame->path = path;
    CALL(String_Concat, path, folder, frame->slot);
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &frame->folder, 1);
    CALL(String_Tidy, &frame->line, 1);

    VCALL(surface, SURFACE_CREATE_CLEARED, 3, 800, 0);

    frame->slot = 0;
    uint32_t sprite = picture(pictures, (int *)&frame->slot);
    CALL(Sprite_DrawRotatedScaled, surface, sprite, 0, 0, 0x80, 0x10000, 0, 0, 0);

    self->base.active = 0;
    return (uint8_t *)self;
}

GAME_DELETE(0x477330, DashRect_Delete, DashRect_Destruct)

/* sets a normalized rectangle (left,top,right,bottom) and a value on an object, flagging whether it is non-degenerate */
GAME_FN(0x477350, THISCALL, void, DashRect_SetRect, (DashRect *self, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t val)) {
    int32_t left = x1, right = x2;
    int32_t top = y1, bottom = y2;
    if (x1 > x2) {
        left = x2;
        right = x1;
    }
    if (y1 > y2) {
        top = y2;
        bottom = y1;
    }
    FIELD(uint32_t, self, 0xc) = val;
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
    if (top != bottom && left != right) {
        self->has_area = 1;
        self->base.active = 1;
        return;
    }
    self->has_area = 0;
    self->base.active = 1;
}

/* draws a line of dashes that run along it: the list's first picture stretched across, its second one down, or the first turned */
GAME_FN(0x4773d0, THISCALL, uint32_t, DashRect_DrawSide, (DashRect *self, uint32_t dst, int x1, int y1, int x2, int y2, uint32_t unused))
{
    Layout *list = &self->pictures;
    int shift = 7 - ((self->phase << 3) / 64 & 7);
    int width, height;
    int index = 0;
    PICTURE_SIZE(picture(list, &index), &width, &height);
    struct rect part;
    uint32_t pic;

    if (y1 == y2) {
        part.left = shift;
        part.top = 0;
        part.right = __builtin_abs(x2 - x1) + shift;
        part.bottom = height;
        index = 0;
        pic = picture(list, &index);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }
    if (x1 == x2) {
        part.left = 0;
        part.top = shift;
        part.right = height;
        part.bottom = __builtin_abs(y2 - y1) + shift;
        index = 1;
        pic = picture(list, &index);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }

    int dx = x2 - x1, dy = y2 - y1;
    part.left = shift;
    part.top = 0;
    part.right = (int)(int64_t)(sqrtl(dy * dy + dx * dx) + shift);
    part.bottom = height;
    int angle = (int)(int64_t)(atan2l(dy, dx) * Sprite_Turn / DashRect_Pi);
    index = 0;
    pic = picture(list, &index);
    return CALL(Sprite_DrawRotatedScaled, dst, pic, x1, y1, angle, 0x10000, 0, &part, 0);
}

/* draws the four sides of the rectangle whose corners are the four dwords */
GAME_FN(0x477610, THISCALL, uint32_t, DashRect_DrawOutline, (DashRect *self, uint32_t dst, volatile uint32_t *corners)) {
    CALL(DashRect_DrawSide, self, dst, corners[0], corners[1], corners[2], corners[1], 9999);
    CALL(DashRect_DrawSide, self, dst, corners[2], corners[1], corners[2], corners[3], 9999);
    CALL(DashRect_DrawSide, self, dst, corners[0], corners[3], corners[2], corners[3], 9999);
    return CALL(DashRect_DrawSide, self, dst, corners[0], corners[1], corners[0], corners[3], 9999);
}

GAME_FN(0x477690, THISCALL, void, DashRect_Update, (DashRect *self)) {
    if (self->animated != 0) {
        self->phase += 1;
    }
}

/* draws the selection: a line when there's no area, a dashed rectangle otherwise */
GAME_FN(0x4776b0, THISCALL, uint32_t, DashRect_Draw, (DashRect *self, uint32_t dst))
{
    if (self->has_area == 1) return CALL(DashRect_DrawOutline, self, dst, &self->left);
    return CALL(DashRect_DrawSide, self, dst, self->left, self->top, self->right, self->bottom, 9999);
}
