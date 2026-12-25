/* Pick attack or defense position */
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../types/keys.h"

/* constructs the dialog, loads its text and lays its two card views out */
GAME_FN(0x4404e0, THISCALL, uint8_t *, PositionDialog_Construct,
        (uint8_t *self, uint32_t text_id, uint32_t card_id, uint32_t face_up))
{
    uint32_t i;
    int32_t width;
    uint32_t height;

    CALL(Popup_Construct, self);
    CALL(Vector_ConstructWithAlloc, self + 0x34, (uint8_t *)guest_frame() + 0x13);
    /* the text style holder sits at 0x48, not where the header's text_style member lands */
    CALL(TextStyle_ConstructHolder, self + 0x48);
    CALL(Layout_Construct, self + 0x5c);

    *(uint32_t *)self = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);

    CALL(Array_ConstructEach, (uint32_t)(self + 0xe8), sizeof(CardView), 2, AT_PositionDialog_ConstructCard, AT_CardView_Destruct);

    width = *(int32_t *)(self + 0x2c);
    *(uint32_t *)self = ADDR(PositionDialog_Vtable);
    if (width <= 200) width = 200;
    height = *(uint32_t *)(self + 0x30) + 100;
    CALL(Dialog_FitSize, self, (uint32_t)width, height);

    for (i = 0; i < 2; i++) {
        CardView *card = (CardView *)(self + 0xe8 + 0xb8 * i);
        uint32_t vtable = card->vtbl;
        uint32_t face_up_bit;
        uint16_t spot_word;
        CardSpot *spot;
        uint32_t card_y;
        uint32_t card_x;

        CALL_THIS(*(uint32_t *)(vtable + 0x10), card, card_id);

        /* place 31 on the player the screen shows, the second card sideways, the first always face up */
        face_up_bit = (i == 0) ? 1u : (face_up & 1u);
        spot_word = (uint16_t)(((((face_up_bit & 1u) << 1) | (i & 1u)) << 14) |
                               (Duel_Seats & 1u) | 0x3eu);

        spot = (CardSpot *)((uint8_t *)guest_frame() + 0x28);
        spot->word = spot_word;
        CALL(CardView_MoveTo, card, spot);
        CALL(CardView_SnapToSpot, card);

        card_y = (uint32_t)(*(int32_t *)(self + 0x30) / 2) + *(uint32_t *)(self + 0x20) - 50u;
        card->to_y = card_y;
        card->target_fixed = 1;
        card_x = *(uint32_t *)(self + 0x1c) + i * 100u - 50u;
        card->to_x = card_x;
        card->x = card_x;
        card->from_x = card_x;
        card->from_y = card_y;
        card->y = card_y;
        card->layer = 0x701;
        card->active = 0;
    }

    return self;
}

GAME_DELETE(0x440670, PositionDialog_Delete, PositionDialog_Destruct)

/* constructs one of the dialog's card views with no card in it */
GAME_FN(0x440690, THISCALL, uint32_t, PositionDialog_ConstructCard, (CardView *self)) {
    return CALL(CardView_Construct, self, -1);
}

/* Destroys the dialog: releases its embedded arrays, vectors, shared reference and string, then calls the base destructor. */
GAME_FN(0x4406a0, THISCALL, uint32_t, PositionDialog_Destruct, (PositionDialog *self)) {
    CALL(Array_DestructEach, self->cards, 0xb8, 2, AT_CardView_Destruct);

    CALL(String_Tidy, &self->dialog.pictures.name, 1);

    self->dialog.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->dialog.pictures.list, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->dialog.pictures.list.images);
    CALL(OwnVec_Clear, &self->dialog.pictures.list.images);
    CALL(AssetList_Destruct, &self->dialog.pictures.list);

    /* the name layout's shared reference and vtable; Dialog.text_style sits three bytes early in the header */
    TextLayoutRef *name_style = &FIELD(TextLayoutRef, self, 0x48);
    name_style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &name_style->layout);
    name_style->layout.vtbl = ADDR(BaseRef_Vtable);
    name_style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    uint32_t text = (uint32_t)self->dialog.text.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t user_count = *users;
        if (user_count == 0 || user_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(user_count - 1);
        }
    }

    self->dialog.text.text = NULL;
    self->dialog.text.length = 0;
    self->dialog.text.room = 0;

    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* marks both cards as chosen and moves the mouse pointer onto the first one */
GAME_FN(0x4407c0, THISCALL, uint32_t, PositionDialog_ShowPointer, (PositionDialog *self)) {
    CardView *card = (CardView *)self->cards;
    card[0].active = 1;
    card[1].active = 1;

    return CALL(PointerGlide_Start, Pointer_Object,
                self->dialog.popup.x - 50,
                self->dialog.popup.height / 2 + self->dialog.popup.y - 50);
}

/* clears both card views' active flag */
GAME_FN(0x440800, THISCALL, uint8_t *, PositionDialog_ClearCardFlags, (PositionDialog *self)) {
    CardView *card = (CardView *)self->cards;
    uint8_t *flag = &card[0].active;
    for (int32_t i = 0; i < 2; i++) {
        *flag = 0;
        flag += sizeof(CardView);
    }
    return flag;
}

static uint32_t GetVfunc(uint32_t obj, uint32_t off)
{
    uint32_t vtbl = *(uint32_t *)obj;
    return *(uint32_t *)(vtbl + off);
}

/* picks the card under the pointer, and on a click answers the dialog with its index */
GAME_FN(0x440820, THISCALL, void, PositionDialog_HandleInput, (PositionDialog *self, uint32_t input))
{
    uint32_t frame = (uint32_t)guest_frame();
    uint32_t *slot_this = (uint32_t *)(frame + 0x8);
    uint32_t *slot_arg = (uint32_t *)(frame + 0x10);

    *slot_this = (uint32_t)self;
    *slot_arg = input;

    /* the input object fills the two slots in; their meaning is not worked out yet */
    CALL_THIS(GetVfunc(input, 0x4), input, slot_this, slot_arg);

    if ((uint8_t)VCALL(self, POPUP_HIT_TEST) == 0)
        return;

    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];

        if ((uint8_t)VCALL(card, CARDVIEW_CONTAINS, *slot_this, *slot_arg) == 0)
            continue;

        Cursor_CardObject = (uint32_t)card;
        CALL(CardView_EnableHoverGlow);

        if ((uint8_t)CALL_THIS(GetVfunc(input, 0x2c), input) == 0 &&
            (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) == 0)
            continue;

        card->effect = 1;
        card->effect_timer = 0x100;
        self->dialog.popup.done = 1;
        self->dialog.popup.answer = i;
        CALL_THIS(GetVfunc(input, 0x18), input);
        CALL(Sound_PlayMenu, 1);
    }
}

/* the dialog can close once both of its cards have stopped moving */
GAME_FN(0x4408d0, THISCALL, uint8_t, PositionDialog_IsIdle, (PositionDialog *self)) {
    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];
        if ((uint8_t)VCALL(card, CARDVIEW_IS_MOVING) != 0)
            return 0;
    }
    return 1;
}

/* lets the pointer glide to the card on the left or right when the direction keys are used */
GAME_FN(0x440900, THISCALL, void, PositionDialog_Update, (PositionDialog *self)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Update, self);
    if (popup->done != 0)
        return;
    if (popup->fade != 0)
        return;

    int32_t x;
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        x = popup->x - 0x32;
    } else {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) == 0)
            return;
        x = popup->x + 0x32;
    }
    int32_t y = popup->height / 2 - 0x32 + popup->y;
    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, popup->y, x, y);
    CALL(Sound_PlayMenu, 0);
}

/* once the dialog has faded in, puts both card views at their places under it */
GAME_FN(0x440970, THISCALL, void, PositionDialog_Draw, (PositionDialog *self, uint32_t arg)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Draw, self, arg);
    if (popup->fade != 0)
        return;

    int32_t y = popup->height / 2 + popup->y - 0x32;
    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];
        int32_t x = popup->x + i * 0x64 - 0x32;
        card->to_y = y;
        card->target_fixed = 1;
        card->to_x = x;
        card->from_x = x;
        card->x = x;
        card->from_y = y;
        card->y = y;
    }
}
