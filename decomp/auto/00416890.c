#include "../decomp.h"

/* Releases the picture reference, layout name and image list before destroying the base objects. */
GAME_FN(0x416890, THISCALL, uint32_t, BustUpReaction_Destruct, (uint8_t *self)) {
    uint8_t *picture_ref = self + 0xac;
    uint8_t *layout = self + 0x20;
    uint8_t *images = layout + 0x5c;
    uint32_t next, object, first, last, entry;
    uint8_t users;

    FIELD(uint32_t, picture_ref, 0) = ADDR(BustUpPictureRef_Vtable);
    next = FIELD(uint32_t, picture_ref, 8);
    if (next != 0) {
        if (next == (uint32_t)picture_ref) {
            object = FIELD(uint32_t, picture_ref, 4);
            if (object != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 0), object, 1);
            }
        } else {
            FIELD(uint32_t, next, 0xc) = FIELD(uint32_t, picture_ref, 0xc);
            FIELD(uint32_t, FIELD(uint32_t, picture_ref, 0xc), 8) = FIELD(uint32_t, picture_ref, 8);
        }
        FIELD(uint32_t, picture_ref, 0xc) = 0;
        FIELD(uint32_t, picture_ref, 8) = 0;
    }
    FIELD(uint32_t, picture_ref, 4) = 0;
    FIELD(uint32_t, picture_ref, 0) = ADDR(BaseRef_Vtable);

    next = FIELD(uint32_t, layout, 0x80);
    if (next != 0) {
        users = FIELD(uint8_t, next - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, next - 1);
        } else {
            FIELD(uint8_t, next - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, layout, 0x80) = 0;
    FIELD(uint32_t, layout, 0x84) = 0;
    FIELD(uint32_t, layout, 0x88) = 0;
    FIELD(uint32_t, layout, 0) = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);

    last = FIELD(uint32_t, layout, 0x64);
    first = FIELD(uint32_t, layout, 0x60);
    (void)last;

    CALL_THIS(AT_OwnVec_DestroyRange, images, first, FIELD(uint32_t, images, 8));
    FIELD(uint32_t, images, 8) = first;
    entry = FIELD(uint32_t, images, 4);
    while (entry != first) {
        CALL(OwnedPtr_Delete, entry, 0);
        entry += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, images, 4));
    FIELD(uint32_t, images, 4) = 0;
    FIELD(uint32_t, images, 8) = 0;
    FIELD(uint32_t, images, 0xc) = 0;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}
