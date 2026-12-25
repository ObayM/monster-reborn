#include "../types/asset_list.h"
#include "../types/popup.h"

/* Frees the layout's string and its images, unlinks the shared game ref, and resets the vtables */
GAME_FN(0x474970, THISCALL, void, WarningScrollBar_Destruct, (Control *self)) {
    uint32_t text = FIELD(uint32_t, self, 0xe4);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    AssetList *assets = &FIELD(AssetList, self, 0x64);
    assets->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), assets, 0x7fffffff);

    Vector *images = &FIELD(Vector, self, 0xc0);
    CALL(OwnVec_Erase, images, (OwnedPtr *)images->first, (OwnedPtr *)images->last);
    CALL(OwnVec_Clear, images);

    CALL(AssetList_Destruct, assets);

    self->vtbl = ADDR(Control_Vtable);
    SharedRef *ref = &self->game;
    ref->vtbl = ADDR(MouseRef_Vtable);
    SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x24), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            next->prev = prev;
            prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}
