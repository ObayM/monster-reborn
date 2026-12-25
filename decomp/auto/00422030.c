#include "../decomp.h"

/* destructor: puts the text sprite's base vtable on, destroys its font part and the sprite itself, then frees the name's text */
GAME_FN(0x422030, THISCALL, void, LanGame_Destruct, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x14) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);

    CALL(Font_Destruct, (uint32_t *)((char *)self + 0x94));
    CALL(Surface_Destruct, (uint32_t *)((char *)self + 0x14));

    {
        uint32_t text = FIELD(uint32_t, self, 0x08);
        if (text != 0) {
            char *block = (char *)(text - 1);
            char uses = *block;
            if (uses == 0 || uses == (char)0xff) {
                CALL(Mem_Free, block);
            } else {
                *block = (char)(uses - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
}
