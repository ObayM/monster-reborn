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
