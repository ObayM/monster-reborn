#include "../decomp.h"

/* destroys each stored 16-byte object, frees their buffer, clears the container, and releases the shared reference */
GAME_FN(0x484570, THISCALL, void, WarningRef_DestructList, (uint8_t *self)) {
    uint32_t end = FIELD(uint32_t, self, 0x18);
    uint32_t cur = FIELD(uint32_t, self, 0x14);
    while (cur != end) {
        uint8_t *item = (uint8_t *)cur;
        uint32_t vtbl = FIELD(uint32_t, item, 0x00);
        uint32_t dtor = FIELD(uint32_t, (uint8_t *)vtbl, 0x00);
        CALL_THIS(dtor, item, 0);
        cur += 0x10;
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0x14));
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(PanelRef_Vtable);
    uint32_t ref = FIELD(uint32_t, self, 0x08);
    if (ref != 0) {
        if (ref == (uint32_t)self) {
            uint32_t owner = FIELD(uint32_t, self, 0x04);
            if (owner != 0) {
                uint8_t *ownerp = (uint8_t *)owner;
                uint32_t vtbl = FIELD(uint32_t, ownerp, 0x00);
                uint32_t dtor = FIELD(uint32_t, (uint8_t *)vtbl, 0x00);
                CALL_THIS(dtor, ownerp, 1);
            }
        } else {
            uint8_t *refp = (uint8_t *)ref;
            FIELD(uint32_t, refp, 0x0c) = FIELD(uint32_t, self, 0x0c);
            uint32_t next = FIELD(uint32_t, self, 0x0c);
            FIELD(uint32_t, (uint8_t *)next, 0x08) = FIELD(uint32_t, self, 0x08);
        }
        FIELD(uint32_t, self, 0x0c) = 0;
        FIELD(uint32_t, self, 0x08) = 0;
    }
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(SharedRef_BaseVtable);
}
