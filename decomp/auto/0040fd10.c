#include "../decomp.h"

/* tears down the object and its member containers, then calls the base destructor */
GAME_FN(0x40fd10, THISCALL, uint32_t, Pointer_Destruct, (void *self)) {
    uint8_t *thisp = (uint8_t *)self;
    uint8_t *object_list;
    uint32_t key;
    uint32_t upper_out = 0;
    uint32_t lower_out = 0;
    uint32_t erase_out = 0;
    uint32_t count;
    uint32_t *upper_ptr, *lower_ptr;
    uint32_t lower, upper;
    uint32_t items, entry, end;
    uint32_t vtbl, dtor;
    uint8_t *images;
    uint32_t text;
    uint8_t users;
    uint8_t *owned;
    uint32_t first, last;

    *(uint32_t *)(thisp + 0x00) = ADDR(Pointer_Vtable);
    object_list = thisp + 0xf4;
    *(uint32_t *)(thisp + 0xf4) = ADDR(ObjectList_Vtable);
    key = (uint32_t)(uintptr_t)object_list;

    upper_ptr = (uint32_t *)CALL(DwordMap_FindUpper, (void *)ADDR(ObjectList_Set), &upper_out, &key);
    lower_ptr = (uint32_t *)CALL(DwordMap_FindLower, (void *)ADDR(ObjectList_Set), &lower_out, &key);
    lower = *(uint32_t *)(uintptr_t)lower_ptr;
    upper = *(uint32_t *)(uintptr_t)upper_ptr;

    count = 0;
    CALL(DwordMap_Distance, lower, upper, &count, lower_out);
    CALL(DwordMap_EraseRange, (void *)ADDR(ObjectList_Set), &erase_out, lower, upper);

    if ((uint32_t)(uintptr_t)object_list != 0)
        items = (uint32_t)(uintptr_t)object_list + 4;
    else
        items = 0;

    end = *(uint32_t *)(uintptr_t)(items + 8);
    entry = *(uint32_t *)(uintptr_t)(items + 4);
    while (entry != end) {
        vtbl = *(uint32_t *)(uintptr_t)entry;
        dtor = *(uint32_t *)(uintptr_t)vtbl;
        CALL_THIS(dtor, (void *)(uintptr_t)entry, 0);
        entry += 0x10;
    }

    CALL(Mem_Free, (void *)(uintptr_t)*(uint32_t *)(uintptr_t)(items + 4));
    *(uint32_t *)(uintptr_t)(items + 4) = 0;
    *(uint32_t *)(uintptr_t)(items + 8) = 0;
    *(uint32_t *)(uintptr_t)(items + 0xc) = 0;

    images = thisp + 0x68;
    text = *(uint32_t *)(thisp + 0xe8);
    if (text != 0) {
        users = *(uint8_t *)(uintptr_t)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (void *)(uintptr_t)(text - 1));
        } else {
            *(uint8_t *)(uintptr_t)(text - 1) = (uint8_t)(users - 1);
        }
    }
    *(uint32_t *)(thisp + 0xe8) = 0;
    *(uint32_t *)(thisp + 0xec) = 0;
    *(uint32_t *)(thisp + 0xf0) = 0;

    *(uint32_t *)(images) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (void *)images, 0x7fffffff);

    owned = images + 0x5c;
    first = *(uint32_t *)(owned + 4);
    last = *(uint32_t *)(owned + 8);
    CALL(OwnVec_Erase, (void *)owned, first, last);

    first = *(uint32_t *)(owned + 4);
    last = *(uint32_t *)(owned + 8);
    CALL_THIS(AT_OwnVec_DestroyRange, (void *)owned, first, last);

    CALL(Mem_Free, (void *)(uintptr_t)*(uint32_t *)(uintptr_t)(owned + 4));
    *(uint32_t *)(owned + 4) = 0;
    *(uint32_t *)(owned + 8) = 0;
    *(uint32_t *)(owned + 0xc) = 0;

    CALL(AssetList_Destruct, (void *)images);
    return CALL(SoftCursor_Destruct, (void *)thisp);
}
