/* Yes or no window */
#include "../types/deck_windows.h"
#include "../pictures.h"

/* builds the question window's layouts once, then registers their exit handler */
GAME_FN(0x473330, THISCALL, uint32_t, QuestionWindow_StaticInit, (uint32_t self)) {
    CALL(QuestionWindow_ConstructLayouts, self);
    return CALL(QuestionWindow_RegisterLayoutsExit);
}

static void copy_bytes(char *dst, const char *src, uint32_t n) {
    while (n) { *dst++ = *src++; n--; }
}

/* builds the two global strings deck_c/overwrite.txt and deck_c/replay_quest.txt (ref-counted string objects) */
GAME_FN(0x473340, THISCALL, void, QuestionWindow_ConstructLayouts, (uint32_t self)) {
    uint8_t alloc_byte = (uint8_t)(self >> 24);
    String *layouts = (String *)ADDR(QuestionWindow_Layouts);
    String *overwrite = &layouts[0];
    String *replay = &layouts[1];
    const char *overwrite_path = (const char *)STR(0x5ebecc, "deck_c/overwrite.txt");
    const char *replay_path = (const char *)STR(0x5ec64c, "deck_c/replay_quest.txt");

    overwrite->alloc = alloc_byte;
    uint32_t overwrite_len = 0;
    while (overwrite_path[overwrite_len]) overwrite_len++;
    String_Reset(overwrite);
    if (CALL(String_Reserve, overwrite, overwrite_len, 1) & 0xff) {
        copy_bytes(overwrite->text, overwrite_path, overwrite_len);
        overwrite->length = overwrite_len;
        overwrite->text[overwrite_len] = 0;
    }

    replay->alloc = alloc_byte;
    uint32_t replay_len = 0;
    while (replay_path[replay_len]) replay_len++;
    String_Reset(replay);
    uint32_t max_size = CALL_THIS(AT_String_MaxSize, replay);
    if (max_size < replay_len) {
        CALL(String_ThrowLengthError);
    }
    char *text = replay->text;
    if (text != NULL && (uint8_t)text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        if (replay_len == 0) {
            text[-1]--;
            CALL(String_Tidy, replay, 0);
            return;
        }
        CALL(String_Grow, replay, replay_len);
        text = replay->text;
    } else {
        if (replay_len == 0) {
            CALL(String_Tidy, replay, 1);
            return;
        }
        uint32_t room = replay->room;
        if (!(room <= 0x1f && room >= replay_len)) {
            CALL(String_Tidy, replay, 1);
            CALL(String_Grow, replay, replay_len);
            text = replay->text;
        }
    }
    copy_bytes(text, replay_path, replay_len);
    text = replay->text;
    replay->length = replay_len;
    text[replay_len] = 0;
}

/* registers QuestionWindow_DestructLayouts with the runtime routine at Exit_Register */
GAME_FN(0x473490, CDECLCALL, uint32_t, QuestionWindow_RegisterLayoutsExit, (void)) {
    return CALL(Exit_Register, AT_QuestionWindow_DestructLayouts);
}

/* destroys the two layout strings by running RefString_Tidy on each of them */
GAME_FN(0x4734a0, CDECLCALL, uint32_t, QuestionWindow_DestructLayouts, (void)) {
    return CALL(Array_DestructEach, ADDR(QuestionWindow_Layouts), 0x10, 2, AT_RefString_Tidy);
}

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

GAME_DELETE(0x473670, QuestionWindow_Delete, QuestionWindow_Destruct)

/* the String release as written out here, it stores the lowered count instead of counting down in place */
static void Release_Name(char *text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* destructor: the two buttons, the pictures, then the base */
GAME_FN(0x473690, THISCALL, uint32_t, QuestionWindow_Destruct, (QuestionWindow *self)) {
    CALL(Array_DestructEach, self->buttons, sizeof(Button), 2, AT_Button_Destruct);

    /* the list of buttons: run each SharedRef's destructor, then free the array */
    SharedRef *end = (SharedRef *)self->panel.buttons.last;
    for (SharedRef *ref = (SharedRef *)self->panel.buttons.first; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = 0;
    self->panel.buttons.last = 0;
    self->panel.buttons.end = 0;

    Layout *pictures = &self->panel.pictures;
    Release_Name(pictures->name.text);
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* ImageList_Vtable + 0x14, the release-everything entry */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    /* drop every picture: move the empty tail down over the whole range, then delete what is left */
    Vector *images = &pictures->list.images;
    uint32_t moved = CALL(Vector8_MoveObjects, images->last, images->last, images->first);
    CALL(OwnVec_DestroyRange, moved, images->last);
    images->last = (uint8_t *)moved;
    for (uint8_t *image = images->first; image != (uint8_t *)moved; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = 0;
    images->last = 0;
    images->end = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* loads the buttons of the window's kind, then moves the mouse pointer onto one of the loaded pictures */
GAME_FN(0x473800, THISCALL, uint32_t, QuestionWindow_ShowButtons, (QuestionWindow *self, uint32_t kind)) {
    Vector *buttons = &self->panel.buttons;
    uint8_t *last = buttons->last;
    uint8_t *first = buttons->first;
    uint32_t moved = CALL(Vector_AssignRefs, last, last, first);

    CALL_THIS(AT_Vector_DestroyRefs, buttons, moved, buttons->last);
    buttons->last = (uint8_t *)moved;

    int32_t i;
    for (i = 0; i < QuestionWindow_ButtonCounts[kind]; i++) {
        Button *button = &self->buttons[i];
        uint32_t mouse = CALL(Panel_GetMouse, self);

        CALL(Button_Load, button, QuestionWindow_ButtonFiles[2 * kind + i], ADDR(InputRef_Vtable), mouse, 0, 0);

        int32_t placement = FIELD(int32_t, button->pictures.list.names, 4);
        VCALL(button, BUTTON_SET_POS, self->panel.x + placement / 1000, self->panel.y + placement % 1000);

        FIELD(uint32_t, button, 0xc) = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, self, button);
        button->active = 0;
    }

    /* the size starts as the loop counter and the index as zero, in the original too */
    int32_t width = i;
    int32_t height;
    int32_t index = 0;

    Layout *pictures = &self->buttons[0].pictures;
    VCALL(pictures->list.ref.obj, 0, &index);
    VCALL(pictures, 8, index, -1);
    uint32_t *picture_flags = (uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x28);
    picture_flags[index] = 0;
    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    Surface *surface = images[index].ptr;
    VCALL(surface, SURFACE_GET_SIZE, &width, &height);

    return CALL(PointerGlide_Start, Pointer_Object, self->buttons[0].x + width / 2, self->buttons[0].y + height / 2);
}

/* per-tick update of the question window: a click or the cancel key plays a sound and starts closing,
 * the buttons are laid out and polled, then the panel runs its own update */
GAME_FN(0x4739a0, THISCALL, uint32_t, QuestionWindow_Update, (QuestionWindow *self)) {
    uint32_t x = 0, y = 0;
    int32_t state;

    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    state = self->panel.state;
    self->panel.x = x;

    if (state == PANEL_OPEN) {
        uint32_t pressed = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)((uint32_t)Game_Instance + 0x410), 0x14);
        if (pressed == 0) {
            uint8_t *mouse = (uint8_t *)self->panel.mouse;
            pressed = (uint8_t)CALL_THIS((*(uint32_t **)mouse)[10], mouse);
        }
        if (pressed != 0) {
            if (self->panel.unknown_c8 == 0 && (uint8_t)VCALL(self, PANEL_IS_ANIMATING) == 0) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        {
            int32_t count = QuestionWindow_ButtonCounts[self->kind];
            int32_t i = 0;
            Button *button = self->buttons;
            while (i < count) {
                uint8_t *names = (uint8_t *)button->pictures.list.names;
                int32_t packed = *(int32_t *)(names + 4);
                int32_t button_x = packed / 1000;
                int32_t button_y = packed % 1000;
                VCALL(button, BUTTON_SET_POS, button_x + self->panel.x, button_y + self->panel.y);
                VCALL(button, BUTTON_UPDATE);
                i++;
                button++;
                count = QuestionWindow_ButtonCounts[self->kind];
            }
        }

        {
            int32_t count = QuestionWindow_ButtonCounts[self->kind];
            if (count > 0) {
                int32_t i = 0;
                while (self->buttons[i].clicked == 0) {
                    i++;
                    if (i >= count) break;
                }
                if (i < count) {
                    (&self->chosen)[self->panel.page] = i;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                }
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 4) != 0)
        CALL(Panel_PointAtNextButton, self);
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 3) != 0)
        CALL(Panel_PointAtPrevButton, self);
    return CALL(Panel_Update, self);
}

/* draws the question window onto target: the picture of its current page, and its buttons once it is fully open */
GAME_FN(0x473b80, THISCALL, void, QuestionWindow_Draw, (QuestionWindow *self, void *target))
{
    uint32_t page;
    int32_t unknown;
    int32_t offset[2];
    int32_t size[2];
    int32_t rect[4];
    void *image_list = self->panel.pictures.list.ref.obj;
    page = self->panel.page;
    VCALL(image_list, 0, &page);
    Layout *layout = &self->panel.pictures;
    VCALL(layout, 8, page, -1);
    uint32_t *page_flags = FIELD(uint32_t *, self, 0x38);
    page_flags[page] = 0;
    OwnedPtr *page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
    Surface *picture = (Surface *)page_pictures[page].ptr;
    VCALL(picture, SURFACE_SET_KEY_BYTES, 0, 0xff, 0);

    if (self->panel.page == 1)
        return;

    CALL(Panel_GetOpeningRect, self, offset, rect, size, &unknown);
    int32_t state = self->panel.state;

    if (state == PANEL_OPEN) {
        page = self->panel.page;
        image_list = self->panel.pictures.list.ref.obj;
        VCALL(image_list, 0, &page);
        VCALL(layout, 8, page, -1);
        page_flags = FIELD(uint32_t *, self, 0x38);
        page_flags[page] = 0;
        int32_t x = self->panel.x;
        int32_t y = self->panel.y;
        page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
        picture = (Surface *)page_pictures[page].ptr;
        VCALL(target, 8, picture, x, y, 0, 0, 0);

        int32_t count = QuestionWindow_ButtonCounts[self->kind];
        for (int32_t i = 0; i < count; i++) {
            VCALL(&self->buttons[i], BUTTON_DRAW, target);
            count = QuestionWindow_ButtonCounts[self->kind];
        }
        return;
    }

    if (state == PANEL_OPENING || state == PANEL_SWITCHING || state == PANEL_CLOSING) {
        page = self->panel.page;
        image_list = self->panel.pictures.list.ref.obj;
        VCALL(image_list, 0, &page);
        VCALL(layout, 8, page, -1);
        page_flags = FIELD(uint32_t *, self, 0x38);
        page_flags[page] = 0;
        int32_t y = self->panel.y + offset[1];
        int32_t x = self->panel.x + offset[0];
        page_pictures = (OwnedPtr *)self->panel.pictures.list.images.first;
        picture = (Surface *)page_pictures[page].ptr;
        VCALL(target, 0x10, picture, x, y, unknown, rect, size, 0);
    }
}

/* counts the page up to at most 1; while it is still below 1, the window opens again without its buttons */
GAME_FN(0x473d50, THISCALL, void, QuestionWindow_OnClosed, (QuestionWindow *self))
{
    int32_t page = self->panel.page + 1;
    if (page >= 1)
        page = 1;
    self->panel.page = page;
    if (page < 1) {
        CALL(QuestionWindow_ShowButtons, self, 0);
        self->panel.progress = 0;
        self->panel.state = PANEL_OPENING;
    }
    self->panel.base.active = 0;
}
