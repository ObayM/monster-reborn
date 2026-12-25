/* Message with an OK button */
#include "../types/asset_list.h"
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

GAME_DELETE(0x473f40, NoticeWindow_Delete, NoticeWindow_Destruct)

GAME_FN(0x473f60, THISCALL, uint32_t, NoticeWindow_Destruct, (NoticeWindow *self)) {
    Layout *pictures = &self->panel.pictures;

    CALL(Array_DestructEach, &self->ok, sizeof(Button), 1, AT_Button_Destruct);

    /* the list of buttons: run each SharedRef's destructor, then free the array */
    {
        uint8_t *ref = self->panel.buttons.first;
        uint8_t *end = self->panel.buttons.last;
        for (; ref != end; ref += sizeof(SharedRef)) {
            uint32_t vtbl = FIELD(uint32_t, ref, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0), ref, 0);
        }
    }
    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = 0;
    self->panel.buttons.last = 0;
    self->panel.buttons.end = 0;

    /* release the layout's name */
    {
        char *text = pictures->name.text;
        if (text != 0) {
            uint8_t *users = (uint8_t *)text - 1;
            uint8_t count = *users;
            if (count == 0 || count == 0xff)
                CALL(Mem_Free, users);
            else
                *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* ImageList_Vtable + 0x14, the release-everything entry */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    /* unload every picture: move the OwnedPtr range down onto itself, then delete each one */
    {
        uint32_t images_last = FIELD(uint32_t, self, 0x74);
        uint32_t images_first = FIELD(uint32_t, self, 0x70);
        uint32_t moved = CALL(Vector8_MoveObjects, images_last, images_last, images_first);
        CALL(OwnVec_DestroyRange, moved, FIELD(uint32_t, self, 0x74));
        FIELD(uint32_t, self, 0x74) = moved;

        uint8_t *picture = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x70);
        uint8_t *picture_end = (uint8_t *)(uintptr_t)moved;
        for (; picture != picture_end; picture += 8) {
            CALL(OwnedPtr_Delete, picture, 0);
        }
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0x70));
    Vector *images = &pictures->list.images;
    images->first = 0;
    images->last = 0;
    images->end = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* which row of the button tables this notice kind and page use */
static uint32_t NoticeWindow_Row(NoticeWindow *self) {
    return self->panel.page + self->kind * 4u;
}

static int32_t NoticeWindow_ButtonCount(NoticeWindow *self) {
    return NoticeWindow_ButtonCounts[NoticeWindow_Row(self)];
}

/* rebuilds the panel's buttons for its kind and page, then glides the mouse pointer onto the chosen one */
GAME_FN(0x4740d0, THISCALL, void, NoticeWindow_ShowButtons, (NoticeWindow *self)) {
    Panel *panel = &self->panel;
    Vector *buttons = &panel->buttons;
    uint8_t *kept_end = (uint8_t *)CALL(Vector_AssignRefs, buttons->last, buttons->last, buttons->first);
    CALL(Vector_DestroyRefs, kept_end, buttons->last);
    buttons->last = kept_end;

    for (int32_t i = 0; i < NoticeWindow_ButtonCount(self); i++) {
        Button *button = &self->ok + i;
        uint32_t mouse = CALL(Panel_GetMouse, panel);
        uint32_t name_index = NoticeWindow_Row(self) + i;
        CALL(Button_Load, button, NoticeWindow_ButtonNames[name_index], ADDR(InputRef_Vtable), mouse, 0u, 0u);

        int32_t packed_position = *(int32_t *)(button->pictures.list.names + 4);
        VCALL(button, BUTTON_SET_POS, packed_position / 1000 + panel->x, packed_position % 1000 + panel->y);

        ((ScreenObject *)button)->layer = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, panel, button);
        button->active = 0;
    }

    int32_t chosen = NoticeWindow_DefaultChoice[self->kind * 4];
    if (chosen == -1)
        return;

    Button *button = &self->ok + chosen;
    uint32_t slot = 0;
    VCALL(button->pictures.list.ref.obj, 0, &slot);
    VCALL(&button->pictures, 0x08, slot, 0xffffffffu);

    uint32_t *slot_users = FIELD(uint32_t *, button, 0x38);
    slot_users[slot] = 0;

    OwnedPtr *image = (OwnedPtr *)button->pictures.list.images.first + slot;
    int32_t width;
    int32_t height;
    VCALL(image->ptr, SURFACE_GET_SIZE, &width, &height);

    int32_t target_x = button->x + width / 2;
    int32_t target_y = button->y + height / 2;
    CALL(PointerGlide_Start, Pointer_Object, target_x, target_y);
}

/* how many buttons the window's current kind and page shows, from a table of button counts */
static int32_t Update_NoticeWindow_ButtonCount(NoticeWindow *self)
{
    uint32_t slot = self->panel.page + self->kind * 4u;
    return *(int32_t *)(uintptr_t)(ADDR(NoticeWindow_ButtonCounts) + slot * 4u);
}

/* per-frame update: refreshes timestamps, runs the "state 2" slot update pass, and invokes subsystem hooks */
GAME_FN(0x4742b0, THISCALL, uint32_t, NoticeWindow_Update, (NoticeWindow *self))
{
    uint32_t x = 0, y = 0;

    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    self->panel.x = x;

    if (self->panel.state == PANEL_OPEN) {
        uint32_t confirmed;

        if ((CALL(Keys_IsPressed, (uint8_t *)Game_Instance + 0x410, 0x14) & 0xff) != 0) {
            confirmed = 1;
        } else {
            confirmed = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self->panel.mouse, 0), 0x28),
                                  self->panel.mouse) & 0xff;
        }

        if (confirmed != 0) {
            if (self->panel.unknown_c8 == 0) {
                if ((VCALL(self, PANEL_IS_ANIMATING) & 0xff) == 0) {
                    self->panel.progress = 0;
                    self->panel.state = PANEL_CLOSING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                }
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        int32_t count = Update_NoticeWindow_ButtonCount(self);
        if (count > 0) {
            Button *button = &self->ok;
            int32_t i = 0;
            do {
                int32_t packed = *(int32_t *)(uintptr_t)(button->pictures.list.names + 4);
                VCALL(button, BUTTON_SET_POS, packed / 1000 + self->panel.x, packed % 1000 + self->panel.y);
                VCALL(button, BUTTON_UPDATE);
                button++;
                i++;
                count = Update_NoticeWindow_ButtonCount(self);
            } while (i < count);
        }

        count = Update_NoticeWindow_ButtonCount(self);
        if (count > 0) {
            Button *button = &self->ok;
            int32_t i = 0;
            for (;;) {
                if (button->clicked) {
                    *(uint32_t *)(self->unknown_1b8 + self->panel.page * 4u) = i;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                    break;
                }
                i++;
                button++;
                if (i >= count) break;
            }
        }
    }

    if ((CALL(Keys_IsPressed, Keys_Object, 4) & 0xff) != 0)
        CALL(Panel_PointAtNextButton, self);
    if ((CALL(Keys_IsPressed, Keys_Object, 3) & 0xff) != 0)
        CALL(Panel_PointAtPrevButton, self);
    return CALL(Panel_Update, self);
}

/* has the page's background picture loaded, its number is left in *page */
static void LoadPagePicture(Layout *pictures, int32_t *page)
{
    VCALL(pictures->list.ref.obj, 0, page);
    VCALL(pictures, ASSETLIST_USE, *page, -1);
    ((int32_t *)((AssetList *)pictures)->age.data)[*page] = 0;
}

/* how many buttons the window has on its page */
static int32_t ButtonCount(NoticeWindow *self)
{
    return NoticeWindow_ButtonCounts[self->panel.page + self->kind * 4];
}

/* Draws the current page's picture, and the button once the window is open. */
GAME_FN(0x4744a0, THISCALL, void, NoticeWindow_Draw, (NoticeWindow *self, Surface *target)) {
    if (self->panel.page == 1)
        return;

    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *pictures = &self->panel.pictures;
    int32_t *page = (int32_t *)(frame + 0x10);

    CALL(Panel_GetOpeningRect, self, frame + 0x18, frame + 0x28, frame + 0x20, frame + 0x14);

    switch (self->panel.state) {
    case PANEL_OPENING:
    case PANEL_SWITCHING:
    case PANEL_CLOSING: {
        *page = self->panel.page;
        LoadPagePicture(pictures, page);

        uint32_t offset_y = ORIG_STACK(uint32_t, 0x1c);
        uint32_t alpha = ORIG_STACK(uint32_t, 0x14);
        uint32_t y = self->panel.y + offset_y;
        uint32_t offset_x = ORIG_STACK(uint32_t, 0x18);
        uint32_t x = self->panel.x + offset_x;
        uint32_t number = ORIG_STACK(uint32_t, 0x10);
        uint32_t sprite = (uint32_t)((OwnedPtr *)pictures->list.images.first)[number].ptr;

        VCALL(target, 0x10, sprite, x, y, alpha, frame + 0x28, frame + 0x20, 0);
        return;
    }
    case PANEL_OPEN: {
        *page = self->panel.page;
        LoadPagePicture(pictures, page);

        int32_t y = self->panel.y;
        int32_t x = self->panel.x;
        uint32_t sprite = (uint32_t)((OwnedPtr *)pictures->list.images.first)[*page].ptr;
        VCALL(target, SURFACE_COPY_KEYED, sprite, x, y, 0, 0, 0);

        for (int32_t i = 0; i < ButtonCount(self); i++)
            VCALL(&self->ok + i, BUTTON_DRAW, target);
        return;
    }
    }
}

/* counts up to 1; below that it also shows the first page (NoticeWindow_ShowButtons) and starts again */
GAME_FN(0x474630, THISCALL, int32_t, NoticeWindow_OnClosed, (NoticeWindow *self)) {
    int32_t page = self->panel.page + 1;
    if (page > 1) {
        page = 1;
    }
    self->panel.page = page;
    if (page < 1) {
        CALL(NoticeWindow_ShowButtons, self);
        self->panel.state = PANEL_OPENING;
        self->panel.progress = 0;
        page = 0;
    }
    self->panel.base.active = 0;
    return page;
}
