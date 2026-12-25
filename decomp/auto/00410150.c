#include "../decomp.h"

/* releases owned buffers and subobjects, then clears the object's containers */
GAME_FN(0x410150, THISCALL, void, DeckStore_Destruct, (uint8_t *self)) {
    uint32_t p;
    uint8_t *hdr;
    uint8_t v;
    uint8_t *sub;
    uint32_t end;
    uint8_t *it;

    p = FIELD(uint32_t, self, 0x7c);
    if (p != 0) {
        hdr = (uint8_t *)p - 1;
        v = *hdr;
        if (v == 0 || v == 0xff) {
            (void)CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(v - 1);
        }
    }
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x80) = 0;
    FIELD(uint32_t, self, 0x84) = 0;

    sub = self + 0x34;
    FIELD(uint32_t, sub, 0) = ADDR(SaveFile_Vtable);
    (void)CALL(GameFile_Close, sub);

    p = FIELD(uint32_t, sub, 0x38);
    if (p != 0) {
        hdr = (uint8_t *)p - 1;
        v = *hdr;
        if (v == 0 || v == 0xff) {
            (void)CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(v - 1);
        }
    }
    FIELD(uint32_t, sub, 0x38) = 0;
    FIELD(uint32_t, sub, 0x3c) = 0;
    FIELD(uint32_t, sub, 0x40) = 0;
    (void)CALL(GameFile_Destruct, sub);

    FIELD(uint32_t, self, 0x14) = ADDR(Buffer_Vtable);

    (void)CALL(Mem_Free, FIELD(uint32_t, self, 0x1c));
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x24) = 0;

    end = FIELD(uint32_t, self, 0x0c);
    it = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x08);
    while (it != (uint8_t *)(uintptr_t)end) {
        uint32_t fn = **(uint32_t **)it;
        (void)CALL_THIS(fn, it, 0);
        it += 0x10;
    }

    (void)CALL(Mem_Free, FIELD(uint32_t, self, 0x08));
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
}
