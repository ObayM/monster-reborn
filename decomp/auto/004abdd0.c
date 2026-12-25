#include "../types/surface.h"

/* calls vtbl[0xd8], then vtbl[0xe0](width, height, keyed, 0); on failure calls Surface_ApplyKeyColor and Surface_SetFillColor(0) */
GAME_FN(0x4abdd0, THISCALL, uint32_t, Surface_CreateCleared, (Surface *self, uint32_t width, uint32_t height, uint32_t keyed)) {
    VCALL(self, SURFACE_RESET_KEY_COLOR);
    uint32_t use_key;
    if ((keyed & 0xff) == 0 && self->wants_alpha == 0) {
        use_key = 0;
    } else {
        use_key = 1;
    }
    uint32_t made = VCALL(self, SURFACE_CREATE, width, height, use_key, 0);
    ORIG_STACK(uint32_t, -20) = 0x4abe0a;
    if (made == 0) {
        CALL(Surface_ApplyKeyColor, self);
        CALL(Surface_SetFillColor, self, 0);
        ORIG_STACK(uint32_t, -8) = 0x4abe1e;
        return 0;
    }
    return made;
}
