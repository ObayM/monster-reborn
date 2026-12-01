#include "../decomp.h"

/* asks the object at this+8 for an item by id, resets the embedded ref at this+0x1c to it, links it back and activates it, then stores the id */
GAME_FN(0x55c780, THISCALL, uint32_t, sub_55c780, (uint8_t *self, int32_t id)) {
    uint32_t ret = 0;
    if (id != -1) {
        uint8_t *src = (uint8_t *)FIELD(uint32_t, self, 0x8);
        uint32_t obj = CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, src, 0), 0), src, id, 0, 0);
        uint8_t *sub = self + 0x1c;
        CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, sub, 0), 4), sub, 0, 0);
        if (obj != 0) {
            FIELD(uint32_t, sub, 0x4) = obj;
            FIELD(uint32_t, sub, 0xc) = (uint32_t)sub;
            FIELD(uint32_t, sub, 0x8) = (uint32_t)sub;
        }
        FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, self, 0x20), 0x4) = (uint32_t)self;
        uint8_t *o = (uint8_t *)FIELD(uint32_t, self, 0x20);
        ret = CALL_THIS(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, o, 0), 0xc), o, 0, 0);
        FIELD(int32_t, self, 0x2c) = id;
    }
    return ret;
}
