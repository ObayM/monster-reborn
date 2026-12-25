#include "../decomp.h"

/* Lets go of the balloon's text-layout reference and frees its picture layout, then the base cleanup. */
GAME_FN(0x484a40, THISCALL, uint32_t, Balloon_Destruct, (uint8_t *self)) {
    uint32_t ref_next;
    uint32_t layout_obj;
    uint32_t ref_prev, ref_prev_read, ref_next_read;
    uint32_t obj_vtbl, delete_fn;
    uint8_t *pictures;
    uint8_t *text, *block;
    uint8_t users;
    uint32_t images_first, images_last, moved_last, old_last;
    uint8_t *images;
    uint8_t *slot, *moved_end;
    uint32_t first;

    FIELD(uint32_t, self, 0xa8) = ADDR(SharedRef_TextLayoutVtable);
    ref_next = FIELD(uint32_t, self, 0xb0);
    if (ref_next != 0) {
        if ((uint8_t *)ref_next == self + 0xa8) {
            layout_obj = FIELD(uint32_t, self, 0xac);
            if (layout_obj != 0) {
                obj_vtbl = *(uint32_t *)layout_obj;
                delete_fn = *(uint32_t *)obj_vtbl;
                CALL_THIS(delete_fn, (void *)layout_obj, 1);
            }
        } else {
            ref_prev = FIELD(uint32_t, self, 0xb4);
            FIELD(uint32_t, (uint8_t *)ref_next, 0xc) = ref_prev;
            ref_prev_read = FIELD(uint32_t, self, 0xb4);
            ref_next_read = FIELD(uint32_t, self, 0xb0);
            FIELD(uint32_t, (uint8_t *)ref_prev_read, 0x8) = ref_next_read;
        }
        FIELD(uint32_t, self, 0xb4) = 0;
        FIELD(uint32_t, self, 0xb0) = 0;
    }
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xa8) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, self, 0xa4) = ADDR(TextLayoutRef_BaseVtable);

    pictures = self + 0x18;
    text = (uint8_t *)FIELD(uint32_t, pictures, 0x80);
    if (text != 0) {
        block = text - 1;
        users = *block;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, block);
        } else {
            *block = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, pictures, 0x80) = 0;
    FIELD(uint32_t, pictures, 0x84) = 0;
    FIELD(uint32_t, pictures, 0x88) = 0;
    FIELD(uint32_t, pictures, 0x0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    images_first = FIELD(uint32_t, pictures, 0x60);
    images_last = FIELD(uint32_t, pictures, 0x64);
    images = pictures + 0x5c;
    moved_last = CALL(Vector8_MoveObjects, images_last, images_last, images_first);
    old_last = FIELD(uint32_t, images, 0x8);
    CALL_THIS(AT_OwnVec_DestroyRange, images, moved_last, old_last);
    FIELD(uint32_t, images, 0x8) = moved_last;

    moved_end = (uint8_t *)moved_last;
    slot = (uint8_t *)FIELD(uint32_t, images, 0x4);
    while (slot != moved_end) {
        CALL(OwnedPtr_Delete, slot, 0);
        slot += 8;
    }
    first = FIELD(uint32_t, images, 0x4);
    CALL(Mem_Free, first);
    FIELD(uint32_t, images, 0x4) = 0;
    FIELD(uint32_t, images, 0x8) = 0;
    FIELD(uint32_t, images, 0xc) = 0;
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
