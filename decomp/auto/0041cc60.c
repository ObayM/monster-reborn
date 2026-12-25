#include "../decomp.h"

/* constructor for a circular-list node object: stores a value, sets vtable, links to itself if flag is set */
GAME_FN(0x41cc60, THISCALL, void *, SharedRef_InitTextLayout, (uint32_t *self, uint32_t obj, uint32_t flag)) {
    self[1] = obj;
    self[0] = ADDR(SharedRef_TextLayoutVtable);
    if ((uint8_t)flag != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return self;
    }
    self[3] = 0;
    self[2] = 0;
    return self;
}
