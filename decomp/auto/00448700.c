#include "../types/image_list.h"
#include "../pictures.h"
#include "../types/screen_object.h"

/* Frees the child screens, the title text and the picture list, then the base classes. */
GAME_FN(0x448700, THISCALL, uint32_t, UiObject_Destruct, (uint8_t *self)) {
    uint8_t *child = FIELD(uint8_t *, self, 0xe0);
    uint8_t *child_end = FIELD(uint8_t *, self, 0xe4);
    if (child != child_end) {
        do {
            VCALL(child, SCREEN_OBJECT_DELETE, 0);
            child += 0x10;
        } while (child != child_end);
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    /* the title, a shared std::string */
    uint32_t text = FIELD(uint32_t, self, 0x90);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    /* the picture list object at self + 0x10 */
    ImageList *list = (ImageList *)(self + 0x10);
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    uint8_t *kept = list->images.first;
    CALL(OwnVec_DestroyRange, kept, list->images.last);
    list->images.last = kept;

    OwnedPtr *picture = (OwnedPtr *)list->images.first;
    if (picture != (OwnedPtr *)kept) {
        do {
            CALL(OwnedPtr_Delete, picture, 0);
            ++picture;
        } while (picture != (OwnedPtr *)kept);
    }
    CALL(Mem_Free, list->images.first);
    list->images.first = NULL;
    list->images.last = NULL;
    list->images.end = NULL;

    CALL(AssetList_Destruct, list);
    return CALL(ScreenObject_Destruct, self);
}
