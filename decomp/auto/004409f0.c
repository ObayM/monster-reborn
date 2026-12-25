#include "../types/dialogs.h"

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
