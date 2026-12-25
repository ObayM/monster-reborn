#include "../types/image_list.h"

/* Frees the explosion effect: its layout file name and picture vector, then the image list and the screen object base */
typedef struct ExplosionEffect ExplosionEffect;
struct ExplosionEffect {
    uint8_t pad00[0x20];        /* 0x00  the ScreenObject base */
    Layout layout;              /* 0x20 */
};
_Static_assert(offsetof(ExplosionEffect, layout) == 0x20, "ExplosionEffect.layout");

GAME_FN(0x451390, THISCALL, uint32_t, ExplosionEffect_Destruct, (ExplosionEffect *self)) {
    uint8_t *text = self->layout.name.text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
    String_Reset(&self->layout.name);
    self->layout.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->layout.list, 0x7fffffff);

    uint8_t *first = self->layout.list.images.first;
    uint8_t *last = self->layout.list.images.last;
    uint8_t *entry = first;
    for (; entry != last; entry += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, entry, 0);
    self->layout.list.images.last = first;
    for (entry = self->layout.list.images.first; entry != first; entry += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, entry, 0);
    CALL(Mem_Free, self->layout.list.images.first);
    self->layout.list.images.first = 0;
    self->layout.list.images.last = 0;
    self->layout.list.images.end = 0;

    CALL(AssetList_Destruct, &self->layout.list);
    return CALL(ScreenObject_Destruct, self);
}
