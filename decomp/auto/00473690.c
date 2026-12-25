#include "../decomp.h"

/* destructor: tears down member arrays/vectors, then the base subobject at +0x10, then calls the base dtor */
GAME_FN(0x473690, THISCALL, uint32_t, QuestionWindow_Destruct, (uint32_t self)) {
    uint32_t pictures, images, end, entry, text, first, last;
    uint8_t *users;
    uint8_t user_count;

    CALL(Array_DestructEach, self + 0xf0, 200, 2, AT_Button_Destruct);
    end = FIELD(uint32_t, self, 0xe4);
    entry = FIELD(uint32_t, self, 0xe0);
    while (entry != end) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, entry, 0), 0), entry, 0);
        entry += 0x10;
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    pictures = self + 0x10;
    text = FIELD(uint32_t, pictures, 0x80);
    if (text != 0) {
        users = (uint8_t *)(text - 1);
        user_count = *users;
        if (user_count == 0 || user_count == 0xff) {
            CALL(Mem_Free, (uint32_t)users);
        } else {
            *users = (uint8_t)(user_count - 1);
        }
    }
    FIELD(uint32_t, pictures, 0x80) = 0;
    FIELD(uint32_t, pictures, 0x84) = 0;
    FIELD(uint32_t, pictures, 0x88) = 0;
    FIELD(uint32_t, pictures, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    first = FIELD(uint32_t, pictures, 0x60);
    last = FIELD(uint32_t, pictures, 0x64);
    images = pictures + 0x5c;
    end = CALL(Vector8_MoveObjects, last, last, first);
    CALL(OwnVec_DestroyRange, end, FIELD(uint32_t, images, 8));
    FIELD(uint32_t, images, 8) = end;
    entry = FIELD(uint32_t, images, 4);
    while (entry != end) {
        CALL(OwnedPtr_Delete, entry, 0);
        entry += 8;
    }
    CALL(Mem_Free, FIELD(uint32_t, images, 4));
    FIELD(uint32_t, images, 4) = 0;
    FIELD(uint32_t, images, 8) = 0;
    FIELD(uint32_t, images, 0xc) = 0;
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
