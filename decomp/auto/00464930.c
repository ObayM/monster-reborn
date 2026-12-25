#include "../decomp.h"

/* allocates and initialises a 0x90-byte object, links it into a list slot of the container and returns the new entry */
GAME_FN(0x464930, THISCALL, uint32_t, DeckTable_AddTile, (uint32_t self, uint32_t arg1, int32_t *idx, uint32_t arg3)) {
    uint32_t obj[4];
    uint32_t slot = (uint32_t)(*idx + 2) * 0x10 + self;
    int32_t count;
    uint32_t p;
    uint32_t edi;
    int32_t i;
    uint32_t t;
    uint32_t fn;

    if (FIELD(uint32_t, slot, 4) == 0) {
        count = 0;
    } else {
        count = ((int32_t)(FIELD(uint32_t, slot, 8) - FIELD(uint32_t, slot, 4))) >> 4;
    }

    p = CALL(Mem_Alloc, 0x90);
    if (p != 0) {
        uint16_t dx, ax;
        CALL(ScreenObject_Construct, p, 1);
        CALL(CardArt_ConstructBase, p + 0x10);
        FIELD(uint32_t, p, 0x14) = 0xffffffff;
        FIELD(uint32_t, p, 0x64) = 0;
        FIELD(uint32_t, p, 0x5c) = 0;
        dx = FIELD(uint16_t, p, 0x6e);
        FIELD(uint32_t, p, 0x68) = 0;
        FIELD(uint32_t, p, 0x60) = 0;
        ax = FIELD(uint16_t, p, 0x6c);
        dx = (uint16_t)((dx & 0x3fc0) | 0x8014);
        ax = (uint16_t)((ax & 0x3ffe) | 0x8000);
        FIELD(uint8_t, p, 0x1c) = 0;
        FIELD(uint32_t, p, 0) = ADDR(CardTile_Vtable);
        FIELD(uint32_t, p, 0x54) = 0;
        FIELD(uint32_t, p, 0x58) = 0;
        FIELD(uint32_t, p, 0x78) = 0x10000;
        FIELD(uint32_t, p, 0x7c) = 0;
        FIELD(uint32_t, p, 0x80) = 0;
        FIELD(uint8_t, p, 0x84) = 0;
        FIELD(uint32_t, p, 0x70) = 0xffffffff;
        FIELD(uint16_t, p, 0x6e) = dx;
        FIELD(uint16_t, p, 0x6c) = ax;
        FIELD(uint32_t, p, 0xc) = 0;
        DeckTable_ShowPointed = 1;
        FIELD(uint32_t, p, 0x74) = 0x100;
        FIELD(uint8_t, p, 0x1d) = 0;
        FIELD(uint32_t, p, 0x4c) = 0;
        FIELD(uint8_t, p, 0x1e) = 0;
        FIELD(uint32_t, p, 0x20) = 0;
        FIELD(uint32_t, p, 0x44) = 0;
        FIELD(uint32_t, p, 0x48) = 0;
        DeckTable_SelectedTile = 0;
        FIELD(uint32_t, p, 0x50) = arg1;
        FIELD(uint32_t, p, 0x14) = arg1;
    }

    edi = (uint32_t)(*idx + 2) * 0x10 + self;
    CALL(SharedRef_ConstructTile, (uint32_t)(uintptr_t)obj, 0, 0);
    fn = *(uint32_t *)(uintptr_t)(obj[0] + 4);
    CALL_THIS(fn, (uint32_t)(uintptr_t)obj);
    if (p != 0) {
        obj[1] = p;
        obj[3] = (uint32_t)(uintptr_t)obj;
        obj[2] = (uint32_t)(uintptr_t)obj;
    }
    CALL(Vector_InsertTileRef, edi, FIELD(uint32_t, edi, 8), (uint32_t)(uintptr_t)obj);
    CALL(SharedRef_DestructTile, (uint32_t)(uintptr_t)obj);

    i = (int32_t)((uint32_t)count << 4);
    t = FIELD(uint32_t, FIELD(uint32_t, self, ((uint32_t)*idx << 4) + 0x24), (uint32_t)i + 4);
    FIELD(uint32_t, t, 0x18) = (uint32_t)*idx;
    CALL(DeckTable_ChangeCount, self, arg1, (uint32_t)*idx, arg3);
    FIELD(uint32_t, self, 0x100 + (uint32_t)*idx * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, self, ((uint32_t)*idx << 4) + 0x24), (uint32_t)i + 4);
}
