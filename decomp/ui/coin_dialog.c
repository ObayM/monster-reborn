/* Pick a side of the coin */
#include "../types/asset_list.h"
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"

typedef struct CoinDialogFrame {
    uint8_t unknown_00[0x13];
    uint8_t alloc;              /* 0x13  an empty allocator */
    CoinDialog *self;           /* 0x14 */
    uint32_t *out_args;         /* 0x18 */
    String prefix;              /* 0x1c */
    String layout_name;         /* 0x2c */
    uint8_t unknown_3c[0x10];
    Layout *coins;              /* 0x4c */
} CoinDialogFrame;
_Static_assert(offsetof(CoinDialogFrame, prefix) == 0x1c && offsetof(CoinDialogFrame, coins) == 0x4c,
               "CoinDialogFrame");

/* builds the coin dialog: the base popup, its text and pictures, and the coin layout it shows */
GAME_FN(0x4409f0, THISCALL, uint32_t, CoinDialog_Construct, (CoinDialog *self, uint32_t text_id)) {
    CoinDialogFrame *frame = (CoinDialogFrame *)guest_frame();
    Layout *coins;
    uint32_t path[4];

    frame->self = self;
    CALL(ScreenObject_Construct, self, 1u);

    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    self->dialog.popup.answer = 0;
    self->dialog.popup.dragging = 0;
    self->dialog.popup.done = 0;
    self->dialog.popup.layer = 0x700;
    self->dialog.popup.fade = 0x100;

    self->dialog.text.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &self->dialog.text, 0u);
    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, &self->dialog.pictures);

    self->dialog.popup.vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0u);

    coins = &self->coins;
    frame->coins = coins;
    CALL(AssetList_Construct, coins);

    coins->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &coins->list.images);

    coins->list.vtbl = ADDR(ImageList_Vtable);
    coins->list.has_load_options = 0;
    coins->list.load_option_c = 0;
    coins->list.load_option_b = 0;
    coins->list.load_option_a = 0;

    coins->name.alloc = *(uint8_t *)&frame->coins;
    CALL(String_Tidy, &coins->name, 0u);

    coins->list.vtbl = ADDR(Layout_Vtable);

    uint32_t width = self->dialog.popup.width;
    self->dialog.popup.vtbl = ADDR(CoinDialog_Vtable);
    if ((int32_t)width <= 0xc8) {
        width = 0xc8;
    }
    uint32_t height = self->dialog.popup.height + 0x32u;
    CALL(Dialog_FitSize, self, width, height);

    uint32_t layout_name = CALL(String_Construct, &frame->layout_name,
                                (const char *)STR(0x5eba6c, "duel/effect/coin.txt"), &frame->coins);
    uint32_t prefix = CALL(String_Construct, &frame->prefix,
                           (const char *)STR(0x5eb5e0, "Mege/y/"), &frame->alloc);

    /* the joined name goes straight into the argument slots of the load */
    uint32_t *out_args = (uint32_t *)frame - 4;
    path[0] = out_args[0];
    path[1] = 0x440b2e;
    path[2] = STR(0x5eb5e0, "Mege/y/");
    path[3] = (uint32_t)&frame->alloc;

    frame->out_args = out_args;
    CALL(String_Concat, path, prefix, layout_name);

    VCALL(coins, 0, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, &frame->prefix, 1u);

    uint8_t *text = (uint8_t *)frame->layout_name.text;
    if (text) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }

    self->chosen_time = 0;
    self->highlighted = -1;

    return (uint32_t)self;
}

GAME_DELETE(0x440bb0, CoinDialog_Delete, CoinDialog_Destruct)

/* tears down the subobjects and resets their vtables */
GAME_FN(0x440bd0, THISCALL, uint32_t, CoinDialog_Destruct, (CoinDialog *self)) {
    uint32_t text = (uint32_t)(uintptr_t)self->coins.name.text;
    if (text != 0) {
        uint32_t users = text - 1;
        uint8_t count = *(uint8_t *)(uintptr_t)users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *(uint8_t *)(uintptr_t)users = (uint8_t)(count - 1);
        }
    }

    self->coins.name.text = NULL;
    self->coins.name.length = 0;
    self->coins.name.room = 0;

    Layout *coins = &self->coins;
    coins->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), coins, 0x7fffffff);

    uint8_t *last = coins->list.images.last;
    uint8_t *first = coins->list.images.first;
    Vector *coin_images = &coins->list.images;
    CALL(OwnVec_Erase, coin_images, first, last);
    CALL(OwnVec_Clear, coin_images);
    CALL(AssetList_Destruct, coins);

    Layout *pictures = &self->dialog.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    Vector *picture_images = &pictures->list.images;
    CALL(OwnVec_DeleteAll, picture_images);
    CALL(OwnVec_Clear, picture_images);
    CALL(AssetList_Destruct, pictures);

    TextLayoutRef *style = &FIELD(TextLayoutRef, self, 0x48);
    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &self->dialog.text, 1);
    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* moves the real mouse pointer to the middle of the coin window's left edge */
GAME_FN(0x440d40, THISCALL, uint32_t, CoinDialog_ShowPointer, (CoinDialog *self)) {
    Popup *popup = &self->dialog.popup;
    int32_t height = popup->height;
    int32_t x = popup->x;
    int32_t y = popup->y;
    int32_t half = height / 2;
    return CALL(PointerGlide_Start, Pointer_Object, x - 0x32, half + y - 0x19);
}

/* the stack frame slots the function uses */
typedef struct {
    int32_t index;              /* 0x00  the picture of the two coins */
    int32_t width;              /* 0x04  of the strip, then of one coin */
    int32_t coin;               /* 0x08 */
    int32_t pointer_y;          /* 0x0c */
    int32_t pointer_x;          /* 0x10 */
    int32_t offset;             /* 0x14  100 for each coin */
    int32_t height;             /* 0x18 */
    uint32_t image;             /* 0x1c */
    uint32_t image_vtbl;        /* 0x20 */
    uint32_t unused_24;
    int32_t center_y;           /* 0x28 */
} Scratch;

static uint32_t coin_picture(CoinDialog *self, int32_t *slot) {
    *slot = 0;
    VCALL(self->coins.list.ref.obj, 0, slot);
    int32_t index = *slot;
    VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;
    return (uint32_t)((OwnedPtr *)self->coins.list.images.first)[index].ptr;
}

/* while the dialog is open, highlights the coin under the pointer and answers with it when it is chosen */
GAME_FN(0x440d70, THISCALL, void, CoinDialog_HandleInput, (CoinDialog *self, void *input)) {
    Scratch *scratch = (Scratch *)guest_frame();
    VCALL(input, 4, &scratch->pointer_x, &scratch->pointer_y);

    self->highlighted = -1;
    if (!(uint8_t)VCALL(self, POPUP_HIT_TEST))
        return;

    uint32_t image = coin_picture(self, &scratch->index);
    PICTURE_SIZE(image, &scratch->width, &scratch->height);
    int32_t size = scratch->width / FIELD(int32_t, self->coins.list.names, 4);
    scratch->coin = 0;
    scratch->offset = 0;
    scratch->width = size;

    do {
        int32_t center_x = self->dialog.popup.x + scratch->offset - 50;
        int32_t center_y = self->dialog.popup.height / 2 + self->dialog.popup.y - 25;
        int32_t face = scratch->coin != 0 ? 13 : 6;
        scratch->center_y = center_y;

        if (scratch->pointer_x >= center_x - scratch->width / 2
            && scratch->pointer_x < center_x + scratch->width / 2
            && scratch->pointer_y >= center_y - scratch->height / 2
            && scratch->pointer_y < center_y + scratch->height / 2) {
            image = coin_picture(self, &scratch->index);
            scratch->image = image;
            scratch->image_vtbl = FIELD(uint32_t, image, 0);

            int32_t hit_y = scratch->pointer_y + scratch->height / 2 - scratch->center_y;
            int32_t hit_x = face * scratch->width + scratch->width / 2 - center_x + scratch->pointer_x;
            if (CALL_THIS(FIELD(uint32_t, scratch->image_vtbl, SURFACE_GET_PIXEL_OPACITY), image, hit_x, hit_y)) {
                int32_t coin = scratch->coin;
                self->highlighted = coin;
                if ((uint8_t)VCALL(input, MOUSE_IS_PRESSED2)
                    || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM)) {
                    self->dialog.popup.done = 1;
                    self->dialog.popup.answer = coin;
                    VCALL(input, 0x18);
                    CALL(Sound_PlayMenu, 1);
                }
            }
        }

        scratch->coin++;
        scratch->offset += 100;
    } while (scratch->offset < 200);
}

/* says the coin has stopped moving once its timer reached 16 */
GAME_FN(0x440f70, THISCALL, uint32_t, CoinDialog_IsIdle, (CoinDialog *self)) {
    return self->chosen_time >= 0x10;
}

/* while the dialog is open, the left and right keys slide the pointer 50 pixels between the two coins */
GAME_FN(0x440f80, THISCALL, void, CoinDialog_Update, (CoinDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done) {
        self->chosen_time++;
        return;
    }
    if (self->dialog.popup.fade != 0) {
        return;
    }
    uint32_t x;
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        x = self->dialog.popup.x - 0x32;
    } else {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) == 0) {
            return;
        }
        x = self->dialog.popup.x + 0x32;
    }
    uint32_t y = (uint32_t)(self->dialog.popup.height / 2) + self->dialog.popup.y - 0x19;
    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, self->dialog.popup.y, x, y);
    CALL(Sound_PlayMenu, 0);
}

/* Draws the two faces of the coin side by side over the window, showing the picture the animation is on */
GAME_FN(0x441000, THISCALL, void, CoinDialog_Draw, (CoinDialog *self, uint32_t target)) {
    int32_t index = 0;
    int32_t width = 0;
    int32_t height = 0;
    int32_t coin = 0;
    int32_t part[4];
    int32_t offset = 0;

    CALL(Dialog_Draw, self, target);

    if (self->dialog.popup.fade != 0)
        return;

    index = 0;
    VCALL(self->coins.list.ref.obj, 0, &index);
    VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
    FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;

    void *image = ((OwnedPtr *)self->coins.list.images.first)[index].ptr;
    PICTURE_SIZE((uint32_t)image, &width, &height);

    /* the first number of the list's first picture is how many coin faces the strip has */
    width = width / FIELD(int32_t, self->coins.list.names, 4);

    coin = 0;
    offset = 0;
    do {
        int32_t face = coin != 0 ? 13 : 6;
        part[0] = face * width;
        part[1] = 0;
        part[2] = (face + 1) * width;
        part[3] = height;

        int highlighted = coin == self->highlighted && (self->chosen_time & 2) == 0;

        index = 0;
        VCALL(self->coins.list.ref.obj, 0, &index);
        VCALL(&self->coins, ASSETLIST_USE, index, 0xffffffffu);
        FIELD(uint32_t *, &self->coins, 0x28)[index] = 0;

        int32_t y = self->dialog.popup.height / 2 - height / 2 + self->dialog.popup.y - 25;
        int32_t x = self->dialog.popup.x - width / 2 + offset - 50;

        image = ((OwnedPtr *)self->coins.list.images.first)[index].ptr;

        if (highlighted)
            VCALL(target, 0x4c, image, x, y, part, 0, 0);
        else
            DRAW_FADED(target, image, x, y, 0x80, part, 0);

        offset += 100;
        coin += 1;
    } while (offset < 200);
}
