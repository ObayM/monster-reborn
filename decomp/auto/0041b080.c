#include "../types/card_info.h"

/* destructor body of the card detail panel: drops the text sprite, the text layout, the style, the html text and the pictures */
GAME_FN(0x41b080, THISCALL, uint32_t, CardInfo_Destruct, (CardInfo *self)) {
    self->vtbl = ADDR(CardInfo_Vtable);
    uint8_t *sprite = self->text_sprite;
    FIELD(uint32_t, sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, sprite + 0x80);
    CALL(Surface_Destruct, sprite);

    TextLayoutRef *ref = &self->text_layout;
    ref->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &ref->layout);
    ref->layout.vtbl = ADDR(BaseRef_Vtable);
    ref->vtbl = ADDR(TextLayoutRef_BaseVtable);

    /* lets go of the style's shared text layout object */
    SharedRef *style = &self->style;
    style->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    uint32_t next = (uint32_t)style->next;
    if (next != 0) {
        if (next == (uint32_t)style) {
            uint32_t obj = (uint32_t)style->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        } else {
            style->next->prev = style->prev;
            style->prev->next = style->next;
        }
        style->prev = NULL;
        style->next = NULL;
    }
    style->obj = NULL;
    style->vtbl = ADDR(BaseRef_Vtable);

    /* lets go of the html text, then empties the string */
    uint32_t text = (uint32_t)self->html.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->html.text = NULL;
    self->html.length = 0;
    self->html.room = 0;

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures);

    self->art_user_vtbl = ADDR(CardArt_Vtable);
    CardArt_Users--;
    if (CardArt_Users == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
