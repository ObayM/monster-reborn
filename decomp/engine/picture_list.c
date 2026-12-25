/* Lists of pictures and layouts, made and filled */
#include "../types/asset_list.h"
#include "../types/image_list.h"

/* constructor that installs vtable ImageList_Vtable and initializes fields */
GAME_FN(0x413890, THISCALL, uint32_t, ImageList_Construct, (ImageList *self)) {
    CALL(AssetList_Construct, self);
    /* the empty allocator byte of the vector holds the high byte of the address */
    self->images.alloc = (uint8_t)((uint32_t)(uintptr_t)self >> 24);
    self->images.first = NULL;
    self->images.last = NULL;
    self->images.end = NULL;
    self->has_load_options = 0;
    self->load_option_c = 0;
    self->load_option_b = 0;
    self->load_option_a = 0;
    self->vtbl = ADDR(ImageList_Vtable);
    return (uint32_t)(uintptr_t)self;
}

/* Loads a list file from under Mege/y/. */
GAME_FN(0x413db0, THISCALL, uint32_t, ImageList_LoadGameFile, (uint32_t *self, uint32_t arg)) {
    /* three std::string objects, kept as the raw dwords the string helpers pass around */
    uint32_t name[4] = {0, 0, 0, 0};
    uint32_t prefix[4] = {0, 0, 0, 0};
    uint32_t path[4] = {0, 0, 0, 0};
    uint8_t empty_alloc = 0;
    uint32_t name_text, prefix_text, result;
    uint8_t *text;
    uint8_t users;

    name_text = CALL(String_Construct, name, arg, (uint32_t)&arg);
    prefix_text = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&empty_alloc);
    CALL(String_Concat, (uint32_t)path, prefix_text, name_text);
    result = CALL_THIS(*(uint32_t *)(*self), self, path[0], path[1], path[2], path[3]);

    text = (uint8_t *)prefix[1];
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }

    text = (uint8_t *)name[1];
    prefix[1] = 0;
    prefix[2] = 0;
    prefix[3] = 0;
    if (text != 0) {
        users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    return result;
}

/* The picture with this number, loading it first if needed. */
GAME_FN(0x417f40, THISCALL, uint32_t, ImageList_Get, (ImageList *self, uint32_t index)) {
    /* the loader may store the clamped index back, so read it again after the call */
    volatile uint32_t *slot = &index;
    uint32_t *loader = (uint32_t *)self->ref.obj;
    VCALL(loader, ASSETLIST_LOAD_FROM_FILE, &index);
    VCALL(self, ASSETLIST_USE, *slot, 0xffffffff);
    FIELD(uint32_t *, self, 0x28)[*slot] = 0;
    return ((uint32_t *)self->images.first)[*slot * 2 + 1];
}

/* constructor: runs the base constructor then installs this class's vtable */
GAME_FN(0x417f80, THISCALL, uint32_t *, ImageList_ConstructBase, (uint32_t *self)) {
    CALL(AssetList_Construct, self);
    self[0] = ADDR(ImageList_BaseVtable);
    return self;
}

/* constructor: calls base ctor, zeroes the vector and load options and the name string, sets vtable Layout_Vtable;
 * the strings' first bytes get the high byte of `this` (stack garbage in the original) */
GAME_FN(0x41ae80, THISCALL, uint32_t, Layout_Construct, (Layout *self)) {
    uint8_t hi = (uint8_t)((uint32_t)self >> 24);
    CALL(AssetList_Construct, self);
    self->list.images.alloc = hi;
    self->list.images.first = NULL;
    self->list.images.last = NULL;
    self->list.images.end = NULL;
    self->list.has_load_options = 0;
    self->list.load_option_c = 0;
    self->list.load_option_b = 0;
    self->list.load_option_a = 0;
    self->name.alloc = hi;
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    self->list.vtbl = ADDR(Layout_Vtable);
    return (uint32_t)self;
}
