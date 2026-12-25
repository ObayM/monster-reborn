#include "../types/deck_windows.h"
#include "../pictures.h"

GAME_FN(0x473f60, THISCALL, uint32_t, NoticeWindow_Destruct, (NoticeWindow *self)) {
    Layout *pictures = &self->panel.pictures;

    CALL(Array_DestructEach, &self->ok, sizeof(Button), 1, AT_Button_Destruct);

    /* the list of buttons: run each SharedRef's destructor, then free the array */
    {
        uint8_t *ref = self->panel.buttons.first;
        uint8_t *end = self->panel.buttons.last;
        for (; ref != end; ref += sizeof(SharedRef)) {
            uint32_t vtbl = FIELD(uint32_t, ref, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0), ref, 0);
        }
    }
    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = 0;
    self->panel.buttons.last = 0;
    self->panel.buttons.end = 0;

    /* release the layout's name */
    {
        char *text = pictures->name.text;
        if (text != 0) {
            uint8_t *users = (uint8_t *)text - 1;
            uint8_t count = *users;
            if (count == 0 || count == 0xff)
                CALL(Mem_Free, users);
            else
                *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* ImageList_Vtable + 0x14, the release-everything entry */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    /* unload every picture: move the OwnedPtr range down onto itself, then delete each one */
    {
        uint32_t images_last = FIELD(uint32_t, self, 0x74);
        uint32_t images_first = FIELD(uint32_t, self, 0x70);
        uint32_t moved = CALL(Vector8_MoveObjects, images_last, images_last, images_first);
        CALL(OwnVec_DestroyRange, moved, FIELD(uint32_t, self, 0x74));
        FIELD(uint32_t, self, 0x74) = moved;

        uint8_t *picture = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x70);
        uint8_t *picture_end = (uint8_t *)(uintptr_t)moved;
        for (; picture != picture_end; picture += 8) {
            CALL(OwnedPtr_Delete, picture, 0);
        }
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0x70));
    Vector *images = &pictures->list.images;
    images->first = 0;
    images->last = 0;
    images->end = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
