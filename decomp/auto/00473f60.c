#include "../pictures.h"

/* tears down the notice window: its ok button, the windows opened on it and the loaded pictures */
GAME_FN(0x473f60, THISCALL, uint32_t, NoticeWindow_Destruct, (uint8_t *self)) {
    uint8_t *pictures = self + 0x10;    /* panel.pictures, the AssetList behind the window */

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0xf0), 0xc8, 1, AT_Button_Destruct);

    /* let go of every window that was opened on top: run each SharedRef's destructor, then free the array */
    {
        uint8_t *window = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xe0);
        uint8_t *window_end = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0xe4);
        for (; window != window_end; window += 0x10) {
            uint32_t vtbl = FIELD(uint32_t, window, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)vtbl, 0), window, 0);
        }
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    /* release the window's own name text, the String at pictures + 0x80 */
    {
        uint32_t users = FIELD(uint32_t, self, 0x90);
        if (users != 0) {
            uint8_t *text = (uint8_t *)(uintptr_t)(users - 1);
            uint8_t count = *text;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, text);
            } else {
                *text = (uint8_t)(count - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    FIELD(uint32_t, pictures, 0) = ADDR(ImageList_Vtable);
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
    FIELD(uint32_t, self, 0x70) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
