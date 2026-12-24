#include "../decomp.h"

/* Loads a picture from a source resource (via HGLOBAL -> IStream) into the object field at 0x10. */
GAME_FN(0x5463e0, THISCALL, uint32_t, Resource_LoadPicture_5463e0, (uint8_t *self, uint8_t *src)) {
    uint32_t src_vtbl = FIELD(uint32_t, src, 0);
    uint32_t hGlobal = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)src_vtbl, 0x2c), src);
    uint32_t pStream = (uint32_t)(uintptr_t)src;   /* the original reuses the argument */

    uint32_t hr = CALL_STD(GAME_VAR(uint32_t, 0x5da344), hGlobal, 0, &pStream);
    if ((int32_t)hr < 0) {
        uint32_t self_vtbl = FIELD(uint32_t, self, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self_vtbl, 0x10), self);
        return 1;
    }

    uint32_t src_vtbl2 = FIELD(uint32_t, src, 0);
    uint32_t lSize = CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)src_vtbl2, 0x30), src);

    hr = CALL_STD(GAME_VAR(uint32_t, 0x5da230), pStream, lSize, 1, 0x5ddaa0, (void *)(self + 0x10));

    uint32_t stream_vtbl = FIELD(uint32_t, (uint8_t *)(uintptr_t)pStream, 0);
    if ((int32_t)hr < 0) {
        CALL_STD(FIELD(uint32_t, (uint8_t *)(uintptr_t)stream_vtbl, 0x08), pStream);
        uint32_t self_vtbl = FIELD(uint32_t, self, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)(uintptr_t)self_vtbl, 0x10), self);
        return 2;
    }

    CALL_STD(FIELD(uint32_t, (uint8_t *)(uintptr_t)stream_vtbl, 0x08), pStream);
    return 0;
}
