#include "../types/dash_rect.h"

/* releases the object's members and tears down the subobject at this+0x14 */
GAME_FN(0x46a930, THISCALL, uint32_t, DashRect_Destruct, (DashRect *self)) {
    uint32_t begin;
    uint32_t end;

    CALL(Surface_Destruct, &self->surface);

    {
        uint32_t text = FIELD(uint32_t, self, 0x94);
        if (text != 0) {
            uint8_t *users = (uint8_t *)(text - 1);
            uint8_t uses = *users;
            if (uses == 0 || uses == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(uses - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;

    FIELD(uint32_t, self, 0x14) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);

    begin = FIELD(uint32_t, self, 0x74);
    end = FIELD(uint32_t, self, 0x78);
    for (uint32_t image = begin; image != end; image += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)image, 0);
    }
    FIELD(uint32_t, self, 0x78) = begin;
    /* first is still begin, so this loop never runs; it is what the inlined clear left behind */
    for (uint32_t image = FIELD(uint32_t, self, 0x74); image != begin; image += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)image, 0);
    }

    CALL(Mem_Free, FIELD(uint32_t, self, 0x74));
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;

    CALL(AssetList_Destruct, &self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
