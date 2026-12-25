/* Window with a text input, destructor */
#include "../decomp.h"

/* tears down the object's subobjects and releases the two reference-counted buffers */
GAME_FN(0x447880, THISCALL, void, InputBox_Destruct, (uint8_t *self)) {
    CALL(Pad_Destruct, (void *)(self + 0x8fc));
    CALL(DirectKeyboard_Destruct, (void *)(self + 0x6e8));
    CALL(KeyBindings_Destruct, (void *)(self + 0x11c));

    *(uint32_t *)(self + 0x40) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, (void *)(self + 0xc0));
    CALL(Surface_Destruct, (void *)(self + 0x40));

    {
        uint32_t pixels = *(uint32_t *)(self + 0x34);
        CALL(Mem_Free, pixels);
    }
    *(uint32_t *)(self + 0x34) = 0;
    *(uint32_t *)(self + 0x38) = 0;
    *(uint32_t *)(self + 0x3c) = 0;

    {
        uint32_t text = *(uint32_t *)(self + 0x1c);
        if (text != 0) {
            uint8_t *header = (uint8_t *)(text - 1);
            uint8_t users = *header;
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, (uint32_t)header);
            } else {
                *header = (uint8_t)(users - 1);
            }
        }
    }
    *(uint32_t *)(self + 0x1c) = 0;
    *(uint32_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0x24) = 0;
}
