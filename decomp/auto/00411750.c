#include "../types/surface.h"

/* returns the lazily created object in slot idx (16-byte slots), creating and initializing it at 800x600 on first use */
GAME_FN(0x411750, THISCALL, uint32_t, Stage_GetLayer, (uint32_t self, uint32_t idx)) {
    uint32_t layer_base = self + (idx << 4);
    if (FIELD(uint32_t, layer_base, 8) == 0) {
        uint32_t made = CALL(Surface_MakeNew);
        uint32_t layer = layer_base + 4;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layer_base, 4), 4), layer);
        if (made != 0) {
            FIELD(uint32_t, layer, 4) = made;
            FIELD(uint32_t, layer, 0xc) = layer;
            FIELD(uint32_t, layer, 8) = layer;
        }
        uint32_t surface = FIELD(uint32_t, layer_base, 8);
        VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, layer_base, 8), 0x7a) = 1;
        return FIELD(uint32_t, layer_base, 8);
    }
    return FIELD(uint32_t, layer_base, 8);
}
