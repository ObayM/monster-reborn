#include "../types/deck_windows.h"
#include "../pictures.h"

/* Yes or no: overwrite the file, or save the replay. */
GAME_FN(0x4734c0, THISCALL, uint32_t, QuestionWindow_Construct,
        (QuestionWindow *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    String path;
    /* The original reuses its own argument slots: 0x4c is the kind, then the picture's slot, 0x50 the mouse,
     * 0x54 and 0x58 where the middle of the window goes */
    uint8_t *frame = (uint8_t *)guest_frame();
    QuestionWindow **saved = (QuestionWindow **)(frame + 0x14);
    int32_t *width = (int32_t *)(frame + 0x0c);
    int32_t *height = (int32_t *)(frame + 0x10);
    int32_t *slot = (int32_t *)(frame + 0x4c);

    *saved = self;
    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, self->buttons, sizeof(Button), 2, AT_Button_Construct, AT_Button_Destruct);

    uint32_t kind = *(uint32_t *)(frame + 0x4c);
    uint32_t mouse = *(uint32_t *)(frame + 0x50);
    self->kind = kind;
    self->panel.base.vtbl = ADDR(QuestionWindow_Vtable);
    self->panel.mouse = mouse;

    uint32_t text = GAME_VAR(uint32_t, 0x5f334c + (kind << 4));
    if (text == 0) text = ADDR(String_Empty);

    uint32_t name = CALL(String_Construct, frame + 0x2c, text, frame + 0x4c);
    uint32_t folder = CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), frame + 0x50);
    *(String **)(frame + 0x18) = &path;
    CALL(String_Concat, &path, folder, name);

    Layout *pictures = &self->panel.pictures;
    uint32_t *words = (uint32_t *)&path;
    VCALL(pictures, 0, words[0], words[1], words[2], words[3]);

    CALL(String_Tidy, frame + 0x1c, 1);
    CALL(String_Tidy, frame + 0x2c, 1);

    uint32_t page = self->panel.page;
    self->panel.base.layer = 0xbbb;
    void *ref = pictures->list.ref.obj;
    *slot = page;
    VCALL(ref, 0, slot);
    VCALL(pictures, 8, *slot, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[*slot] = 0;
    void *picture = ((OwnedPtr *)pictures->list.images.first)[*slot].ptr;
    VCALL(picture, SURFACE_GET_SIZE, width, height);

    int32_t left = *(uint32_t *)(frame + 0x54) - *width / 2;
    int32_t top = *(uint32_t *)(frame + 0x58) - *height / 2;
    uint32_t shown = self->kind;
    self->panel.x = left;
    self->panel.y = top;
    CALL(QuestionWindow_ShowButtons, self, shown);

    self->chosen = -1;
    self->panel.progress = 0;
    self->panel.state = 1;

    return (uint32_t)self;
}
