#include "../types/image_list.h"

static void Name_Release(String *s)
{
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

/* tears down the object and its member containers, then calls the base destructor */
GAME_FN(0x40fd10, THISCALL, uint32_t, Pointer_Destruct, (uint8_t *self)) {
    uint32_t key;
    uint32_t upper_out = 0;
    uint32_t lower_out = 0;
    uint32_t erase_out = 0;

    /* the ObjectList part takes itself out of the set of lists */
    FIELD(uint32_t, self, 0) = ADDR(Pointer_Vtable);
    uint8_t *object_list = self + 0xf4;
    FIELD(uint32_t, object_list, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object_list;

    uint32_t *upper_at = (uint32_t *)CALL(DwordMap_FindUpper, &ObjectList_Set, &upper_out, &key);
    uint32_t *lower_at = (uint32_t *)CALL(DwordMap_FindLower, &ObjectList_Set, &lower_out, &key);
    uint32_t lower = *lower_at;
    uint32_t upper = *upper_at;

    uint32_t count = 0;
    CALL(DwordMap_Distance, lower, upper, &count, lower_out);
    CALL(DwordMap_EraseRange, &ObjectList_Set, &erase_out, lower, upper);

    uint32_t objects = object_list != NULL ? (uint32_t)object_list + 4 : 0;
    Vector *list = (Vector *)objects;
    uint32_t end = (uint32_t)list->last;
    uint32_t entry = (uint32_t)list->first;
    while (entry != end) {
        uint32_t vtbl = FIELD(uint32_t, entry, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), entry, 0);
        entry += sizeof(SharedRef);
    }
    CALL(Mem_Free, list->first);
    list->first = NULL;
    list->last = NULL;
    list->end = NULL;

    Layout *pictures = (Layout *)(self + 0x68);
    Name_Release(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &pictures->list, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL_THIS(AT_OwnVec_DestroyRange, images, images->first, images->last);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &pictures->list);
    return CALL(SoftCursor_Destruct, self);
}
