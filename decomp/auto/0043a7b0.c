#include "../decomp.h"

/* tears down an object's sub-objects and releases its shared-ref slots */
GAME_FN(0x43a7b0, THISCALL, void, ScrollBar_Destruct, (uint8_t *self)) {
    uint32_t text;
    uint8_t *pictures;
    uint8_t *game;
    uint32_t next;

    text = FIELD(uint32_t, self, 0xe4);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    pictures = self + 0x64;
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    {
        uint8_t *images = pictures + 0x5c;
        uint32_t last = FIELD(uint32_t, pictures, 0x64);
        uint32_t first = FIELD(uint32_t, pictures, 0x60);
        CALL(OwnVec_Erase, images, first, last);
        CALL(OwnVec_Clear, images);
    }
    CALL(AssetList_Destruct, pictures);

    FIELD(uint32_t, self, 0x00) = ADDR(Control_Vtable);
    game = self + 4;
    FIELD(uint32_t, game, 0x00) = ADDR(MouseRef_Vtable);
    next = FIELD(uint32_t, game, 0x08);
    if (next != 0) {
        if ((uint8_t *)next == game) {
            uint32_t obj = FIELD(uint32_t, game, 0x04);
            if (obj != 0) {
                uint32_t vtable = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(vtable + 0x24), obj, 1);
            }
        } else {
            uint8_t *node = (uint8_t *)next;
            uint32_t prev = FIELD(uint32_t, game, 0x0c);
            FIELD(uint32_t, node, 0x0c) = prev;
            prev = FIELD(uint32_t, game, 0x0c);
            next = FIELD(uint32_t, game, 0x08);
            FIELD(uint32_t, (uint8_t *)prev, 0x08) = next;
        }
        FIELD(uint32_t, game, 0x0c) = 0;
        FIELD(uint32_t, game, 0x08) = 0;
    }
    FIELD(uint32_t, game, 0x04) = 0;
    FIELD(uint32_t, game, 0x00) = ADDR(BaseRef_Vtable);
}
