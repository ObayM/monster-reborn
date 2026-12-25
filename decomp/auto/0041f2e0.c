#include "../decomp.h"

/* handles a message id (0x5a, 0xb4, 0x10e): lazily creates the matching 0x94-byte object into its slot, then notifies; other ids go to a global's handler */
static void Slot_Create_41f2e0(uint32_t self, uint32_t off, uint32_t id) {
    if (FIELD(uint32_t, self, off + 4) == 0) {
        uint32_t p = CALL(Mem_Alloc, 0x94);
        if (p != 0) {
            uint32_t a = FIELD(uint32_t, self, 4);
            uint32_t g = (uint32_t)CardArt_MiniList;
            CALL(Surface_Construct, p);
            FIELD(uint32_t, p, 0x80) = id;
            FIELD(uint32_t, p, 0x84) = 0;
            FIELD(uint8_t, p, 0x88) = 1;
            FIELD(uint32_t, p, 0x8c) = g;
            FIELD(uint32_t, p, 0x90) = a;
            FIELD(uint32_t, p, 0) = ADDR(CardPicture_Vtable);
        }
        uint32_t slot = self + off;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, slot, 0), 4), slot);
        if (p != 0) {
            FIELD(uint32_t, slot, 4) = p;
            FIELD(uint32_t, slot, 0xc) = slot;
            FIELD(uint32_t, slot, 8) = slot;
        }
    }
}

GAME_FN(0x41f2e0, THISCALL, uint32_t, CardArt_GetFieldPicture, (uint32_t self, int32_t id)) {
    if (id == 0x5a) {
        Slot_Create_41f2e0(self, 8, 0x5a);
        return CALL(CardPicture_Prepare, FIELD(uint32_t, self, 0xc));
    } else if (id == 0xb4) {
        Slot_Create_41f2e0(self, 0x18, 0xb4);
        return CALL(CardPicture_Prepare, FIELD(uint32_t, self, 0x1c));
    } else if (id == 0x10e) {
        Slot_Create_41f2e0(self, 0x28, 0x10e);
        return CALL(CardPicture_Prepare, FIELD(uint32_t, self, 0x2c));
    }
    return CALL(ImageList_Get, (uint32_t)CardArt_MiniList, FIELD(uint32_t, self, 4));
}
