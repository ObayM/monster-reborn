#include "../types/asset_list.h"
#include "../types/deck_windows.h"

/* A warning with a scrolling text. */
GAME_FN(0x474680, THISCALL, uint32_t, WarningWindow_Construct,
        (WarningWindow *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
         uint32_t p4, uint32_t x, uint32_t y))
{
    uint32_t *name = STACK_ARGS(uint32_t, 1);   /* a by-value string: p1..p4 */
    uint32_t path[4];                    /* a String handed on by value through four slots */
    uint32_t folder[4], file[4];         /* folder is first used for the text layout the factory builds */
    uint32_t text_height, text_width;
    int32_t width, height;
    uint8_t alloc;

    CALL(Panel_Construct, &self->panel);
    CALL(ScrollBar_ConstructBase, &self->scroll);
    CALL(ImageList_Construct, &self->scroll.pictures);
    CALL(Vector_ConstructWithAlloc, &self->scroll.pictures.name, &alloc);
    self->scroll.pictures.list.vtbl = ADDR(Layout_Vtable);
    self->scroll.control.vtbl = ADDR(WarningScrollBar_Vtable);

    CALL(Array_ConstructEach, &self->ok, sizeof(Button), 1, AT_Button_Construct, AT_Button_Destruct);

    self->text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, &self->text_layout.layout, 0, 0);
    self->text_layout.vtbl = ADDR(TextLayoutRef_Vtable);

    uint8_t *factory = GAME_VAR(uint8_t *, ADDR(TextLayout_Factory));
    uint32_t made = VCALL(factory, 4, folder);
    CALL(SharedRef_Assign, &self->text_layout.layout, made);

    folder[0] = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, folder);
    folder[0] = ADDR(BaseRef_Vtable);

    CALL(Surface_Construct, &self->text);

    self->panel.base.vtbl = ADDR(WarningWindow_Vtable);
    self->panel.mouse = p0;

    uint32_t file_string = CALL(String_Construct, file, STR(0x5ec664, "deck_c/warning.txt"), &p0);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, folder_string, file_string);

    Layout *pictures = &self->panel.pictures;
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    self->panel.base.layer = 0xbbb;
    uint8_t *surface = (uint8_t *)CALL(ImageList_Get, pictures, 0);
    VCALL(surface, SURFACE_GET_SIZE, &text_width, &text_height);
    VCALL(&self->text, SURFACE_CREATE_CLEARED, text_width, text_height, 0);

    p0 = self->panel.page;   /* p0's slot is the frame index from here on */
    VCALL(pictures->list.ref.obj, 0, &p0);
    VCALL(pictures, ASSETLIST_USE, p0, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[p0] = 0;

    void *frame = ((OwnedPtr *)pictures->list.images.first)[p0].ptr;
    VCALL(frame, SURFACE_GET_SIZE, &width, &height);

    self->panel.x = x - (uint32_t)(width / 2);
    self->panel.y = y - (uint32_t)(height / 2);

    *(uint8_t *)path = (uint8_t)p1;
    CALL(String_Tidy, path, 0);
    CALL(String_AssignSub, path, name, 0, String_NoPosition);
    CALL(WarningWindow_FillText, self, path[0], path[1], path[2], path[3]);

    uint8_t *text = (uint8_t *)name[1];
    self->panel.progress = 0;
    self->panel.state = PANEL_OPENING;

    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }

    return (uint32_t)self;
}
