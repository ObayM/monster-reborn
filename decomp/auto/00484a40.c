#include "../types/card_info.h"
#include "../types/tutorial.h"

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

/* lets go of the balloon's text layout and pictures, then the screen object */
GAME_FN(0x484a40, THISCALL, uint32_t, Balloon_Destruct, (Balloon *self)) {
    TextLayoutRef *text_layout = (TextLayoutRef *)self->text_layout;
    SharedRef *layout = &text_layout->layout;

    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if (layout->next) {
        if (layout->next == layout) {
            if (layout->obj)
                VCALL(layout->obj, 0, 1);
        } else {
            layout->next->prev = layout->prev;
            layout->prev->next = layout->next;
        }
        layout->prev = NULL;
        layout->next = NULL;
    }
    layout->obj = NULL;
    layout->vtbl = ADDR(BaseRef_Vtable);
    text_layout->vtbl = ADDR(TextLayoutRef_BaseVtable);

    Layout *pictures = &self->pictures;
    Release_Name((uint32_t)pictures->name.text);
    String_Reset(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], pictures, 0x7fffffff);

    /* the pictures vector: erases nothing, then destroys what is there */
    Vector *images = &pictures->list.images;
    uint32_t first = FIELD(uint32_t, images, 0x4);
    uint32_t end = FIELD(uint32_t, images, 0x8);
    uint32_t last = CALL(Vector8_MoveObjects, end, end, first);
    CALL_THIS(AT_OwnVec_DestroyRange, images, last, FIELD(uint32_t, images, 0x8));
    FIELD(uint32_t, images, 0x8) = last;
    for (uint8_t *image = FIELD(uint8_t *, images, 0x4); image != (uint8_t *)last; image += 8)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, FIELD(uint32_t, images, 0x4));
    FIELD(uint32_t, images, 0x4) = 0;
    FIELD(uint32_t, images, 0x8) = 0;
    FIELD(uint32_t, images, 0xc) = 0;
    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
