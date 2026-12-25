#include "../decomp.h"

/* releases the object's members and tears down the subobject at this+0x14 */
GAME_FN(0x46a930, THISCALL, uint32_t, DashRect_Destruct, (uint8_t *self)) {
    uint32_t begin;
    uint32_t end;

    CALL(Surface_Destruct, (uint32_t *)(self + 0xa0));

    {
        uint32_t r = FIELD(uint32_t, self, 0x94);
        if (r != 0) {
            uint8_t *p = (uint8_t *)(r - 1);
            uint8_t b = *p;
            if (b == 0 || b == 0xff) {
                CALL(Mem_Free, p);
            } else {
                *p = (uint8_t)(b - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x9c) = 0;

    FIELD(uint32_t, self, 0x14) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (uint32_t *)(self + 0x14), 0x7fffffff);

    begin = FIELD(uint32_t, self, 0x74);
    end = FIELD(uint32_t, self, 0x78);
    for (uint32_t p = begin; p != end; p += 8) {
        CALL(OwnedPtr_Delete, (uint8_t *)p, 0);
    }
    FIELD(uint32_t, self, 0x78) = begin;
    for (uint32_t p = FIELD(uint32_t, self, 0x74); p != begin; p += 8) CALL(OwnedPtr_Delete, (uint8_t *)p, 0);

    CALL(Mem_Free, FIELD(uint32_t, self, 0x74));
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0x7c) = 0;

    CALL(AssetList_Destruct, (uint8_t *)(self + 0x14));
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
