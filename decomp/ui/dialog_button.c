/* The buttons of the duel dialogs */
#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/popup.h"
#include "../types/surface.h"

/* builds a dialog button, the first one also loads the pictures all of them share */
GAME_FN(0x43e2d0, THISCALL, uint32_t *, DialogButton_Construct,
        (DialogButton *self, uint32_t kind, uint32_t place_in_row)) {
    uint32_t scratch[2]; /* the empty allocators of the constructors, then the picture number */

    SharedRef *game = &self->control.game;
    game->obj = NULL;
    game->vtbl = ADDR(MouseRef_Vtable);
    game->prev = NULL;
    game->next = NULL;
    self->control.y = 0;
    self->control.x = 0;
    self->control.origin_y = 0;
    self->control.origin_x = 0;
    self->unknown_24 = 1;
    self->held = 0;
    self->pressed = 0;
    self->hover_time = 0;
    self->press_time = 0;
    self->kind = kind;
    self->unknown_34 = place_in_row;
    self->control.vtbl = ADDR(DialogButton_Vtable);

    scratch[0] = kind;
    scratch[1] = place_in_row;

    uint32_t users = DialogButton_PictureRefs;
    DialogButton_PictureRefs = users + 1;

    if (users == 0) {
        Layout *loaded = (Layout *)CALL(Mem_Alloc, 0x8c);
        scratch[1] = (uint32_t)loaded;

        if (loaded) {
            CALL(ImageList_ConstructBase, loaded);
            CALL(Vector_Construct, &loaded->list.images);
            loaded->list.vtbl = ADDR(ImageList_Vtable);
            loaded->list.has_load_options = 0;
            loaded->list.load_option_c = 0;
            loaded->list.load_option_b = 0;
            loaded->list.load_option_a = 0;
            CALL(Vector_ConstructWithAlloc, &loaded->name, &scratch[0]);
            loaded->list.vtbl = ADDR(Layout_Vtable);
        } else {
            loaded = NULL;
        }

        DialogButton_Pictures = (uint32_t)loaded;

        String file_name, folder_name;
        uint32_t path[4];
        uint32_t file = CALL(String_Construct, &file_name, STR(0x5eba50, "duel/dialog/button_?.txt"), &scratch[0]);
        uint32_t folder = CALL(String_Construct, &folder_name, STR(0x5eb5e0, "Mege/y/"), &scratch[1]);
        CALL(String_Concat, path, folder, file);
        VCALL(loaded, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

        CALL(String_Tidy, &folder_name, 1);
        CALL(String_Tidy, &file_name, 1);
    }

    uint32_t mouse = CALL(Mouse_Get);
    SharedRef mouse_ref;
    scratch[0] = (uint32_t)&mouse_ref;
    mouse_ref.obj = (void *)mouse;
    mouse_ref.vtbl = ADDR(MouseRef_Vtable);
    mouse_ref.prev = NULL;
    mouse_ref.next = NULL;
    CALL(Control_SetMouse, self, mouse_ref.vtbl, mouse_ref.obj, mouse_ref.next, mouse_ref.prev);

    void *pictures = (void *)DialogButton_Pictures;
    scratch[0] = self->kind << 2;
    picture(pictures, (int *)&scratch[0]);
    scratch[0] = (self->kind << 2) + 1;
    picture((void *)DialogButton_Pictures, (int *)&scratch[0]);

    return (uint32_t *)self;
}

GAME_DELETE(0x43e4d0, DialogButton_Delete, DialogButton_Destruct)

/* destructor: drops the button's mouse link and lets go of the shared picture list */
GAME_FN(0x43e4f0, THISCALL, void, DialogButton_Destruct, (DialogButton *self)) {
    SharedRef *ref = &self->control.game;

    self->control.vtbl = ADDR(DialogButton_Vtable);
    if (--DialogButton_PictureRefs == 0) {
        uint32_t pictures = DialogButton_Pictures;
        if (pictures != 0) {
            VCALL((void *)(uintptr_t)pictures, IMAGELIST_DELETE, 1);
            DialogButton_Pictures = 0;
        }
    }

    self->control.vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (ref->next != NULL) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj != NULL)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24), obj, 1);
        } else {
            /* aligned(1): the links are re-read even if the first store clips them */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, ref->next, 0xc) = FIELD(link_t, ref, 0xc);
            FIELD(link_t, FIELD(link_t, ref, 0xc), 0x8) = FIELD(link_t, ref, 0x8);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* moves the button to its spot in the picture list, shifted by the given offset */
GAME_FN(0x43e5b0, THISCALL, uint32_t, DialogButton_Place, (DialogButton *self, uint32_t offset_x, uint32_t offset_y)) {
    uint32_t y = offset_y;
    uint8_t *entries = (uint8_t *)FIELD(uint32_t, (void *)(uintptr_t)DialogButton_Pictures, 0x8);
    uint8_t *entry = entries + self->kind * 0x20;
    uint32_t x = FIELD(uint32_t, entry, 0x4) + offset_x;
    y += FIELD(uint32_t, entry, 0xc);

    self->control.x = x;
    self->control.y = y;
    return offset_y;
}

GAME_FN(0x43e5e0, THISCALL, void, DialogButton_Press, (DialogButton *self)) {
    self->pressed = 1;
    self->press_time = 0x100;
}

/* half of a size, rounded towards zero */
static int32_t half(uint32_t size) {
    return (int32_t)(size + (size >> 31)) >> 1;
}

static void drop_mouse_ref(SharedRef *ref) {
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next) {
        if (ref->next == ref) {
            if (ref->obj)
                VCALL(ref->obj, 0x24, 1);
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
    }
}

/* Tells whether the mouse is on the button, judged on the picture the button is drawn with. */
GAME_FN(0x43e5f0, THISCALL, uint32_t, DialogButton_HitTest, (DialogButton *self)) {
    SharedRef ref;
    uint32_t x, y, width, height;

    SharedRef *mouse = (SharedRef *)VCALL(self, 0x24, &ref);
    VCALL(mouse->obj, 4, &x, &y);
    drop_mouse_ref(&ref);

    int32_t measured = self->kind << 2;
    uint32_t button = picture((void *)DialogButton_Pictures, &measured);
    PICTURE_SIZE(button, &width, &height);

    /* from the top left corner of the picture, which is centered on the button */
    x = x + half(width) - self->control.x - self->control.origin_x;
    y = y + half(height) - self->control.y - self->control.origin_y;

    int32_t tested = self->kind << 2;
    button = picture((void *)DialogButton_Pictures, &tested);
    return VCALL(button, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
}

/* lets go of a local SharedRef copy: unlink it from the ring, or delete the object if it was the only user */
static void LocalRef_Release(SharedRef *ref)
{
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL) {
                CALL_THIS((*(uint32_t **)ref->obj)[9], ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
    }
}

/* grows hover_time while the pointer is on the button and presses it when the game asks for it */
GAME_FN(0x43e780, THISCALL, uint8_t, DialogButton_Update, (DialogButton *self))
{
    int32_t hover = 0;
    if ((VCALL(self, 0x2c) & 0xff) != 0) {
        hover = self->hover_time + 1;
        if (hover > 0xff) hover = 0xff;
    }
    self->hover_time = hover;
    if (hover == 0) {
        SharedRef ref;
        uint32_t got = VCALL(self, 0x24, &ref);
        void *game = *(void **)(got + 4);
        uint32_t over = VCALL(game, 0x0c);
        LocalRef_Release(&ref);
        if ((over & 0xff) == 0) self->held = 0;
        return 0;
    }
    {
        SharedRef ref;
        uint32_t got = VCALL(self, 0x24, &ref);
        void *game = *(void **)(got + 4);
        uint32_t over = VCALL(game, 0x2c);
        LocalRef_Release(&ref);
        if ((over & 0xff) != 0) self->held = 1;
        if (self->held != 0) {
            got = VCALL(self, 0x24, &ref);
            game = *(void **)(got + 4);
            uint32_t press = VCALL(game, 0x38);
            LocalRef_Release(&ref);
            if ((press & 0xff) != 0) {
                self->held = 0;
                CALL(DialogButton_Press, self);
            }
        }
        got = VCALL(self, 0x24, &ref);
        game = *(void **)(got + 4);
        VCALL(game, 0x18);
        LocalRef_Release(&ref);
        return 1;
    }
}

static uint32_t button_picture(uint32_t pictures, int32_t index) {
    return picture((void *)pictures, &index);
}

/* where a picture of this size goes to be centered on the button */
static int32_t left_of(const DialogButton *self, uint32_t width) {
    return self->control.x - (int32_t)width / 2 + self->control.origin_x;
}

static int32_t top_of(const DialogButton *self, uint32_t height) {
    return self->control.y - (int32_t)height / 2 + self->control.origin_y;
}

/* draws the button: its picture, the frame pieces while it is hovered or pressed, and the growing highlight around the text */
GAME_FN(0x43e9c0, THISCALL, uint32_t, DialogButton_Draw, (DialogButton *self, uint32_t target)) {
    uint32_t width, height;
    uint32_t image = button_picture(DialogButton_Pictures, self->kind << 2);
    PICTURE_SIZE(image, &width, &height);

    uint32_t kind = self->kind;
    if (kind == 3) {
        if (self->hover_time != 0 || self->press_time != 0) {
            image = button_picture(DialogButton_Pictures, 15);
            PICTURE_SIZE(image, &width, &height);
            if (self->held == 0 && self->press_time == 0) {
                int32_t alpha = self->hover_time << 4;
                if (alpha > 0x100)
                    alpha = 0x100;
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 3);
                VCALL(target, SURFACE_DRAW_FADED, image, left_of(self, width), top_of(self, height) + 3,
                      alpha, 0, 0, 0);
            } else {
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 4);
                VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 3, 0, 0, 0);
            }
        }
        image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
        PICTURE_SIZE(image, &width, &height);

        if (self->hover_time != 0 || self->press_time != 0) {
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 2);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) - 9, 0, 0, 0);
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 2);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 14, 0, 0, 0);
        } else {
            if (self->unknown_34 == 0) {
                image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
                VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) - 9, 0, 0, 0);
            }
            image = button_picture(DialogButton_Pictures, self->kind * 4 + 1);
            VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height) + 14, 0, 0, 0);
        }

        if (self->press_time != 0)
            self->press_time -= 0x40;
        return 0;
    }

    if (self->press_time != 0) {
        self->press_time -= 0x20;
        image = button_picture(DialogButton_Pictures, kind * 4 + 3);
        VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height), 0, 0, 0);

        int32_t step = (0xe0 - self->press_time) / 32;
        if (step > 3)
            step = 3;
        image = button_picture(DialogButton_Pictures, step + 17);
        PICTURE_SIZE(image, &width, &height);
        /* the second number of the button's hover picture in the list */
        uint32_t names = FIELD(uint32_t, DialogButton_Pictures, 8);
        int32_t shift = FIELD(int32_t, names, (self->kind << 5) + 0x14);
        image = button_picture(DialogButton_Pictures, step + 17);
        return VCALL(target, 0x4c, image, left_of(self, width) + shift, top_of(self, height), 0, 0, 0);
    }

    if (self->hover_time == 0)
        image = button_picture(DialogButton_Pictures, kind * 4 + 1);
    else if (self->held != 0)
        image = button_picture(DialogButton_Pictures, kind * 4 + 3);
    else
        image = button_picture(DialogButton_Pictures, kind * 4 + 2);
    return VCALL(target, 0x4c, image, left_of(self, width), top_of(self, height), 0, 0, 0);
}
