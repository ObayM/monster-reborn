#include "../types/asset_list.h"
#include "../types/image_list.h"
#include "../types/number_font.h"

/* destructor: tears down all sub-objects in the multi-base class, releases referenced globals, sets final vtable */
GAME_FN(0x4853d0, THISCALL, void, TrunkScreen_Destruct, (uint8_t *self)) {
    OwnedArray *entries = (OwnedArray *)(self + 0x444);
    Layout *card_list = (Layout *)(self + 0x37c);
    NumberFont *font = (NumberFont *)(self + 0x370);
    uint8_t *card_info = self + 0x14;
    uint8_t *control = card_info + 0x26c;
    Layout *control_pictures = (Layout *)(control + 0x64);
    Layout *details = (Layout *)(card_info + 0x1e0);

    entries->vtbl = ADDR(IntArray_Vtable);
    if (entries->data != NULL && entries->owns != 0) {
        CALL(Mem_Free, entries->data);
        entries->owns = 0;
    }
    entries->data = NULL;

    CALL(String_Tidy, &card_list->name, 1);
    card_list->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), card_list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &card_list->list.images);
    CALL(OwnVec_Clear, &card_list->list.images);
    CALL(AssetList_Destruct, card_list);

    font->vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }

    CALL(Layout_Destruct, control_pictures);
    *(uint32_t *)control = ADDR(Control_Vtable);
    CALL(SharedRef_DestructMouse, control + 4);
    CALL(String_Tidy, &details->name, 1);
    CALL(ImageList_Destruct, details);
    CALL(CardInfo_Destruct, card_info);
    *(uint32_t *)(self + 0x10) = ADDR(CardArt_Vtable);

    if (--CardArt_Users == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}
