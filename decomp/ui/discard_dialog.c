/* Discard cards from the hand */
#include "../types/card_info.h"
#include "../types/dialogs.h"
#include "../pictures.h"

static uint32_t Frd32(uint32_t a) { return *(const uint32_t *)a; }

static void Fwr32(uint32_t a, uint32_t v) { *(uint32_t *)a = v; }

static void Fwr8(uint32_t a, uint8_t v) { *(uint8_t *)a = v; }

/* Constructor: initializes the object, shared references, global file objects and strings. */
GAME_FN(0x441210, THISCALL, uint32_t, DiscardDialog_Construct, (uint32_t self, uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0};
    uint32_t buf1;
    uint32_t edi, ebp, obj, vtbl, fn, ret, old, len;

    buf1 = (uint32_t)(frame + 0x1c);

    CALL(ScreenObject_Construct, self, 1);

    Fwr32(self + 0x00, ADDR(Popup_Vtable));
    Fwr32(self + 0x10, 0);
    Fwr8(self + 0x18, 0);
    Fwr8(self + 0x19, 0);
    Fwr32(self + 0x0c, 0x700);
    Fwr32(self + 0x14, 0x100);

    Fwr8(self + 0x34, (uint8_t)arg);
    CALL(String_Tidy, self + 0x34, 0);

    edi = self + 0x48;
    Fwr32(edi, ADDR(TextLayoutRef_BaseVtable));
    ebp = edi + 4;
    CALL(SharedRef_InitTextLayout, ebp, 0, 0);
    Fwr32(edi, ADDR(TextLayoutRef_Vtable));

    obj = TextLayout_Factory;
    vtbl = Frd32(obj);
    fn = Frd32(vtbl + 4);
    ret = CALL_THIS(fn, obj, buf1);
    CALL(SharedRef_Assign, ebp, ret);
    CALL(SharedRef_DestructTextLayout, buf1);

    CALL(Layout_Construct, self + 0x5c);
    Fwr32(self, ADDR(Dialog_Vtable));
    CALL(Dialog_LoadText, self, arg, 0);

    Fwr32(self + 0xe8, ADDR(CardArt_Vtable));

    old = CardArt_Users;
    CardArt_Users = old + 1;

    if (old == 0) {
        edi = CALL(Mem_Alloc, 0x8c);
        if (edi != 0) {
            CALL(ImageList_Construct, edi);
            CALL(Vector_ConstructWithAlloc, edi + 0x7c, (uint32_t)(frame + 0x3c));
            Fwr32(edi, ADDR(Layout_Vtable));
        } else {
            edi = 0;
        }
        CardArt_FullList = (Layout *)(edi);

        edi = CALL(Mem_Alloc, 0x8c);
        if (edi != 0) {
            CALL(ImageList_Construct, edi);
            CALL(Vector_ConstructWithAlloc, edi + 0x7c, (uint32_t)(frame + 0x12));
            Fwr32(edi, ADDR(Layout_Vtable));
        } else {
            edi = 0;
        }
        CardArt_MiniList = (Layout *)(edi);

        Fwr8((uint32_t)tmp, (uint8_t)arg);
        CALL(String_Tidy, (uint32_t)tmp, 0);

        len = 0;
        while (*((const uint8_t *)(ADDR(DiscardDialog_ListCardPath) + len)) != 0) {
            len++;
        }
        CALL(String_AssignN, (uint32_t)tmp, STR(0x5eb89c, "Mege/card/list_card.txt"), len);

        obj = (uint32_t)CardArt_FullList;
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL(String_Construct, (uint32_t)tmp, STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)(frame + 0x13));

        obj = (uint32_t)CardArt_MiniList;
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        obj = CALL(ImageList_Get, (uint32_t)CardArt_FullList, 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        obj = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    ret = Frd32(self + 0x30) + 0x28;
    obj = Frd32(self + 0x2c);
    Fwr32(self, ADDR(DiscardDialog_Vtable));
    CALL(Dialog_FitSize, self, obj, ret);

    return self;
}

GAME_DELETE(0x441470, DiscardDialog_Delete, DiscardDialog_Destruct)

/* lets go of the shared card pictures, then takes the Dialog apart */
GAME_FN(0x441490, THISCALL, uint32_t, DiscardDialog_Destruct, (DiscardDialog *self)) {
    Layout *pictures = &self->dialog.pictures;
    TextLayoutRef *style = (TextLayoutRef *)((uint8_t *)self + 0x48);

    self->card_pictures = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        Layout *list = CardArt_FullList;
        if (list) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        list = CardArt_MiniList;
        if (list) {
            VCALL(list, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    CALL(String_Tidy, &pictures->name, 1);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &pictures->list.images);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, &pictures->list);

    style->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &style->layout);
    style->layout.vtbl = ADDR(BaseRef_Vtable);
    style->vtbl = ADDR(TextLayoutRef_BaseVtable);

    char *text = self->dialog.text.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->dialog.text);
    self->dialog.popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}

/* closes the dialog with answer 0 once its fade is over, nothing else is animating and Discard_Step reports it is done */
GAME_FN(0x4415e0, THISCALL, void, DiscardDialog_Update, (DiscardDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done == 0 && self->dialog.popup.fade == 0) {
        if (CALL(CardViews_IsBusy) == 0 && CALL(Discard_Step) != 0) {
            CALL(Popup_Close, self, 0);
        }
    }
}

static uint32_t ReadU32(uint32_t address) { return *(uint32_t *)(uintptr_t)address; }

static void WriteU32(uint32_t address, uint32_t value) { *(uint32_t *)(uintptr_t)address = value; }

typedef struct HalfSize {
    int32_t half_width;
    int32_t half_height;
} HalfSize;
_Static_assert(sizeof(HalfSize) == 8, "HalfSize");

/* Draws the cards left to discard as a row of half-size card pictures. */
GAME_FN(0x441620, THISCALL, void, DiscardDialog_Draw, (uint32_t dialog, uint32_t surface)) {
    CALL(Dialog_Draw, dialog, surface);
    if (ReadU32(dialog + 0x14) != 0)
        return;

    int32_t card_width = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
    int32_t card_height = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight));
    int32_t half_width = card_width / 2;
    int32_t half_height = card_height / 2;
    int32_t step = half_height;
    int32_t count = (int32_t)CALL(Discard_GetLeft);

    {
        uint32_t double_width = (uint32_t)card_width + (uint32_t)card_width;
        int32_t available = (int32_t)(ReadU32(dialog + 0x2c) - double_width);
        int32_t needed = (int32_t)((uint32_t)count * (uint32_t)half_height);
        if (available < needed)
            step = available / count;
    }
    if (count <= 0)
        return;

    uint32_t offset = 0;
    int32_t remaining = count;
    while (remaining != 0) {
        HalfSize size;
        size.half_width = half_width;
        size.half_height = half_height;

        uint32_t x = offset;
        int32_t dialog_width = (int32_t)ReadU32(dialog + 0x2c);
        x -= (uint32_t)(dialog_width / 2);
        int32_t dialog_x = (int32_t)ReadU32(dialog + 0x1c);
        x += (uint32_t)dialog_x;
        x += (uint32_t)card_width;

        uint32_t slot = 0;

        uint32_t list = (uint32_t)CardArt_MiniList;
        uint32_t factory = ReadU32(list + 0x50);
        uint32_t factory_vtbl = ReadU32(factory);
        CALL_THIS(ReadU32(factory_vtbl), factory, (uint32_t)(uintptr_t)&slot);

        uint32_t list_vtbl = ReadU32(list);
        CALL_THIS(ReadU32(list_vtbl + 8), list, slot, 0xffffffffu);

        uint32_t slots = ReadU32(list + 0x28);
        WriteU32(slots + slot * 4u, 0);

        uint32_t surface_vtbl = ReadU32(surface);
        int32_t dialog_height = (int32_t)ReadU32(dialog + 0x30);
        int32_t dialog_y = (int32_t)ReadU32(dialog + 0x20);
        uint32_t picture = ReadU32(ReadU32(list + 0x60) + slot * 8u + 4u);
        uint32_t y = (uint32_t)dialog_y + ((uint32_t)(dialog_height / 2) - (uint32_t)(half_height / 2)) - 0x19u;
        x -= (uint32_t)(half_width / 2);
        uint32_t draw_x = x;

        CALL_THIS(ReadU32(surface_vtbl + 8), surface, picture, draw_x, y, 0, (uint32_t)(uintptr_t)&size, 0);

        offset += (uint32_t)step;
        remaining--;
    }
}
