#include "../types/dialogs.h"

/* builds the coin dialog: the base popup, its text and pictures, and the coin layout it shows */
GAME_FN(0x4409f0, THISCALL, uint32_t, CoinDialog_Construct, (CoinDialog *self, uint32_t text_id)) {
    uint8_t *s = (uint8_t *)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    Layout *coins;
    uint8_t *stale;
    uint32_t path[4];
    uint32_t coin_file, prefix;
    uint32_t width, height;
    uint32_t vtbl, fn;
    uint32_t text;
    uint8_t users, alloc;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)s;
    CALL(ScreenObject_Construct, s, 1u);

    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    self->dialog.popup.answer = 0;
    self->dialog.popup.dragging = 0;
    self->dialog.popup.done = 0;
    self->dialog.popup.layer = 0x700;
    self->dialog.popup.fade = 0x100;

    self->dialog.text.alloc = (uint8_t)text_id;
    CALL(String_Tidy, &self->dialog.text, 0u);
    CALL(TextStyle_ConstructHolder, (void *)(s + 0x48));
    CALL(Layout_Construct, (void *)(s + 0x5c));

    self->dialog.popup.vtbl = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, s, text_id, 0u);

    coins = (Layout *)(s + 0xe8);
    FIELD(uint32_t, frame, 0x4c) = (uint32_t)(uintptr_t)coins;
    CALL(AssetList_Construct, coins);

    coins->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &coins->list.images);

    coins->list.vtbl = ADDR(ImageList_Vtable);
    coins->list.has_load_options = 0;
    coins->list.load_option_c = 0;
    coins->list.load_option_b = 0;
    coins->list.load_option_a = 0;

    alloc = FIELD(uint8_t, frame, 0x4c);
    coins->name.alloc = alloc;
    CALL(String_Tidy, &coins->name, 0u);

    coins->list.vtbl = ADDR(Layout_Vtable);

    width = self->dialog.popup.width;
    self->dialog.popup.vtbl = ADDR(CoinDialog_Vtable);
    if ((int32_t)width <= 0xc8) {
        width = 0xc8;
    }
    height = self->dialog.popup.height + 0x32u;
    CALL(Dialog_FitSize, s, width, height);

    coin_file = CALL(String_Construct, (void *)(frame + 0x2c),
                     (const char *)STR(0x5eba6c, "duel/effect/coin.txt"), (void *)(frame + 0x4c));
    prefix = CALL(String_Construct, (void *)(frame + 0x1c),
                  (const char *)STR(0x5eb5e0, "Mege/y/"), (void *)(frame + 0x13));

    stale = frame - 0x10;
    path[0] = FIELD(uint32_t, stale, 0);
    path[1] = 0x440b2e;
    path[2] = STR(0x5eb5e0, "Mege/y/");
    path[3] = (uint32_t)(uintptr_t)(frame + 0x13);

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)stale;
    CALL(String_Concat, (void *)path, prefix, coin_file);

    vtbl = FIELD(uint32_t, coins, 0);
    fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
    CALL_THIS(fn, coins, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, (void *)(frame + 0x1c), 1u);

    text = FIELD(uint32_t, frame, 0x30);
    if (text != 0) {
        uint8_t *ref = (uint8_t *)(uintptr_t)(text - 1);
        users = *ref;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, ref);
        } else {
            *ref = (uint8_t)(users - 1);
        }
    }

    self->chosen_time = 0;
    self->highlighted = -1;

    return (uint32_t)(uintptr_t)s;
}
