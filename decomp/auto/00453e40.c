#include "../types/image_list.h"

/* takes the object out of ObjectList_Set, drops its references, its share of the card art and its pictures */
GAME_FN(0x453e40, THISCALL, uint32_t, ExodiaEffect_Destruct, (uint8_t *self)) {
    uint32_t list = (uint32_t)(self + 0xa8);
    FIELD(uint32_t, self, 0xa8) = ADDR(ObjectList_Vtable);

    uint32_t key = list;
    uint32_t upper_slot, lower_slot, erase_slot;
    uint32_t *upper = (uint32_t *)CALL(DwordMap_FindUpper, ADDR(ObjectList_Set), &upper_slot, &key);
    uint32_t *lower = (uint32_t *)CALL(DwordMap_FindLower, ADDR(ObjectList_Set), &lower_slot, &key);
    uint32_t last = *upper;
    uint32_t first = *lower;
    uint32_t count = 0;
    CALL(Map_CountRange, first, last, &count);
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), &erase_slot, first, last);

    Vector *refs = (Vector *)(list ? list + 4 : 0);
    uint8_t *item = refs->first;
    uint8_t *items_end = refs->last;
    while (item != items_end) {
        VCALL(item, 0, 0);
        item += sizeof(SharedRef);
    }
    CALL(Mem_Free, refs->first);
    refs->first = NULL;
    refs->last = NULL;
    refs->end = NULL;

    FIELD(uint32_t, self, 0xa4) = ADDR(CardArt_Vtable);
    if (--CardArt_Users == 0) {
        if (CardArt_FullList) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    Layout *pictures = (Layout *)(self + 0x18);
    char *name = pictures->name.text;
    if (name) {
        uint8_t users = name[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, name - 1);
        else
            name[-1] = (uint8_t)(users - 1);
    }
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);
    CALL(OwnVec_Erase, &pictures->list.images, pictures->list.images.first, pictures->list.images.last);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);

    return CALL(ScreenObject_Destruct, self);
}
