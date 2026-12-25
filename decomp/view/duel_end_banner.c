/* The banner at the end of a duel */
#include "../types/image_list.h"
#include "../types/screen_object.h"

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Path(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* the Layout constructor, written out where it was used */
static void Layout_Init(Layout *pictures, uint8_t *allocator) {
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = *allocator;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
}

/* builds the banner shown when the duel ends and loads duel/effect/duelend.txt */
GAME_FN(0x483b10, THISCALL, ScreenObject *, DuelEndBanner_Construct, (ScreenObject *self)) {
    uint8_t name_allocator = ORIG_STACK(uint8_t, 0x12);
    uint8_t path_allocator = ORIG_STACK(uint8_t, 0x13);
    String file, directory, path;
    Layout *pictures = (Layout *)((uint8_t *)self + 0x18);

    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x14) = 0;
    Layout_Init(pictures, &name_allocator);
    self->vtbl = ADDR(DuelEndBanner_Vtable);

    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ebd80, "duel/effect/duelend.txt"), &name_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &path_allocator);
    CALL(String_Concat, &path, directory_string, file_string);
    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);

    CALL(String_Tidy, &directory, 1);
    Release_Path((uint32_t)file.text);
    self->layer = 0xffffffff;
    return self;
}

/* returns nonzero when the flag byte at offset 0x14 and the ScreenObject active flag are both set */
GAME_FN(0x483c40, THISCALL, uint32_t, DuelEndBanner_IsActive, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x14) != 0 && ((ScreenObject *)self)->active != 0;
}

GAME_DELETE(0x483c60, DuelEndBanner_Delete, DuelEndBanner_Destruct)

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Name(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* the pictures vector's clear() and destructor as they were written out here */
static void Pictures_Free(Vector *images) {
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    for (uint8_t *image = first; image != last; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    images->last = first;

    /* the destructor runs over what is left, which is nothing */
    for (uint8_t *image = images->first; image != first; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

/* frees the duel end banner's pictures, then the screen object */
GAME_FN(0x483c80, THISCALL, uint32_t, DuelEndBanner_Destruct, (ScreenObject *self)) {
    Layout *pictures = (Layout *)((uint8_t *)self + 0x18);

    Release_Name((uint32_t)pictures->name.text);
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);
    Pictures_Free(&pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
