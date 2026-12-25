#include "../decomp.h"

/* constructor: sets vtable SharedRef_StringListVtable, stores owner, and initialises a circular-list link (self-linked if flag, else NULL) */
GAME_FN(0x543d90, THISCALL, uint32_t *, SharedRef_InitStringList, (uint32_t *self, uint32_t obj, uint32_t flag)) {
    self[1] = obj;
    self[0] = ADDR(SharedRef_StringListVtable);
    if ((uint8_t)flag != 0) {
        self[3] = (uint32_t)self;
        self[2] = (uint32_t)self;
        return self;
    }
    self[3] = 0;
    self[2] = 0;
    return self;
}
