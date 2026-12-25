#include "../types/deck_windows.h"
#include "../pictures.h"

/* A message with one OK button: success or what is wrong with the deck. */
GAME_FN(0x473da0, THISCALL, uint8_t *, NoticeWindow_Construct,
        (NoticeWindow *self, uint32_t mouse, uint32_t kind, uint32_t x, uint32_t y))
{
    uint32_t combined[4];
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, &self->ok, 0xc8, 1, AT_Button_Construct, AT_Button_Destruct);

    self->panel.base.vtbl = ADDR(NoticeWindow_Vtable);
    self->panel.mouse = mouse;
    self->kind = kind;

    uint32_t kind_string = CALL(String_Construct, (String *)(frame + 0x40),
        (const char *)(uintptr_t)NoticeWindow_Kinds[kind * 4], frame + 0x60);
    uint32_t prefix_string = CALL(String_Construct, (String *)(frame + 0x30),
        (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x64);

    CALL(String_Concat, combined, prefix_string, kind_string);

    VCALL(&self->panel.pictures, 0, combined[0], combined[1], combined[2], combined[3]);

    CALL(String_Tidy, frame + 0x30, 1);
    CALL(String_Tidy, frame + 0x40, 1);

    uint32_t page = self->panel.page;
    self->panel.base.layer = 0xbbb;

    /* the layout's shared object works out which background picture this kind uses */
    void *layout_object = self->panel.pictures.list.ref.obj;
    *(uint32_t *)(frame + 0x60) = page;
    VCALL(layout_object, 0, frame + 0x60);
    uint32_t picture_index = *(uint32_t *)(frame + 0x60);

    VCALL(&self->panel.pictures, 8, picture_index, 0xffffffff);

    uint32_t entries = FIELD(uint32_t, self, 0x38);
    *(uint32_t *)(entries + picture_index * 4) = 0;

    Surface *picture = ((OwnedPtr *)self->panel.pictures.list.images.first)[picture_index].ptr;
    VCALL(picture, SURFACE_GET_SIZE, frame + 0x10, frame + 0x14);

    int32_t width = *(int32_t *)(frame + 0x10);
    int32_t height = *(int32_t *)(frame + 0x14);

    self->panel.x = x - width / 2;
    self->panel.y = y - height / 2;

    CALL(NoticeWindow_ShowButtons, self);

    self->panel.progress = 0;
    self->panel.state = PANEL_OPENING;

    return (uint8_t *)self;
}
