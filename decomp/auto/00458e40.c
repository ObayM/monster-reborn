#include "../types/image_list.h"
#include "../types/keys.h"

/* initializes the ending screen: loads ending/ending.txt into the panel and resets its state */
GAME_FN(0x458e40, THISCALL, uint32_t, Ending_Init, (uint8_t *self)) {
    uint32_t *slotp = (uint32_t *)(guest_frame() + 8);
    ImageList *list = (ImageList *)(self + 0x10);
    uint32_t base, vtbl, idx, ret;
    void *obj;

    base = *(uint32_t *)(self + 0xc);
    *(uint32_t *)(self + 0x9c) = (uint32_t)(uintptr_t)self;
    CALL(KeyBindings_IgnoreUntilUpdate, (GameKeys *)(uintptr_t)(base + 0x410));

    base = *(uint32_t *)(self + 0xc);
    obj = (void *)(uintptr_t)(base + 0x248);
    vtbl = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)(vtbl + 0x18), obj);

    CALL(ImageList_LoadGameFile, (uint32_t *)list, STR(0x5ebe44, "ending/ending.txt"));

    obj = list->ref.obj;
    vtbl = *(uint32_t *)obj;
    *(volatile uint32_t *)slotp = 1;
    CALL_THIS(*(uint32_t *)vtbl, obj, (uint32_t)(uintptr_t)slotp);
    idx = *(volatile uint32_t *)slotp;

    vtbl = *(uint32_t *)list;
    CALL_THIS(*(uint32_t *)(vtbl + 8), list, idx, 0xffffffff);

    FIELD(uint32_t *, list, 0x28)[idx] = 0;

    obj = ((OwnedPtr *)list->images.first)[idx].ptr;
    vtbl = *(uint32_t *)obj;
    ret = CALL_THIS(*(uint32_t *)(vtbl + 0x60), obj, 0xff, 0xff, 0xff);

    *(uint32_t *)(self + 0xa0) = 0;
    return ret;
}
