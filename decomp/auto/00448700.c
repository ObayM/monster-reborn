#include "../decomp.h"

/* Destructor-like cleanup: frees two internal containers, releases a refcounted string, resets vtable */
GAME_FN(0x448700, THISCALL, uint32_t, UiObject_Destruct, (uint8_t *self)) {
    uint32_t p = FIELD(uint32_t, self, 0xe0);
    uint32_t end = FIELD(uint32_t, self, 0xe4);
    if (p != end) {
        do {
            uint32_t vtbl = *(uint32_t *)p;
            CALL_THIS(*(uint32_t *)vtbl, (void *)p, 0);
            p += 0x10;
        } while (p != end);
    }
    CALL(Mem_Free, FIELD(uint32_t, self, 0xe0));
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;

    uint32_t str = FIELD(uint32_t, self, 0x90);
    if (str != 0) {
        uint8_t *hdr = (uint8_t *)(str - 1);
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    uint8_t *sub = self + 0x10;
    FIELD(uint32_t, sub, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    uint32_t ebx = FIELD(uint32_t, sub, 0x60);
    uint8_t *vec = sub + 0x5c;

    CALL(OwnVec_DestroyRange, ebx, FIELD(uint32_t, vec, 0x08));
    FIELD(uint32_t, vec, 0x08) = ebx;

    uint32_t elem = FIELD(uint32_t, vec, 0x04);
    if (elem != ebx) {
        do {
            CALL(OwnedPtr_Delete, (void *)elem, 0);
            elem += 8;
        } while (elem != ebx);
    }
    CALL(Mem_Free, FIELD(uint32_t, vec, 0x04));
    FIELD(uint32_t, vec, 0x04) = 0;
    FIELD(uint32_t, vec, 0x08) = 0;
    FIELD(uint32_t, vec, 0x0c) = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
