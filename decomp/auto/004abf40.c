#include "../types/surface.h"

/* runs two virtual hooks, then either attaches a fresh DirectDraw backbuffer to this Surface
 * or falls back to building a plain one from the primary's size */
GAME_FN(0x4abf40, THISCALL, uint32_t, Surface_CreateBackBuffer, (Surface *self, Surface *primary, char *direct_ok)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot1 = (uint32_t *)(frame + 0x10);
    uint32_t *slot2 = (uint32_t *)(frame + 0x14);
    uint32_t ddraw;
    uint32_t result;

    VCALL(self, SURFACE_RELEASE);
    VCALL(self, SURFACE_RESET_KEY_COLOR);
    result = CALL(ThreadTable_GetDisplay);
    if (FIELD(uint32_t, result, 8) == 0) {
        return 1;
    }
    primary = (Surface *)*slot1;
    direct_ok = (char *)*slot2;
    if (*direct_ok != '\0') {
        *slot2 = (self->system_memory != 0 ? 0x800u : 0u) + 4;
        ddraw = CALL(Surface_GetDirectDraw, primary);
        result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x30), ddraw, slot2, &self->ddraw);
        if (result == 0) {
            VCALL(primary, SURFACE_GET_SIZE, &self->width, &self->height);
            CALL(Surface_FillRect, self, 0);
            CALL(Surface_InitFromDirectDraw, self);
            return 0;
        }
        *direct_ok = '\0';
    }
    VCALL(primary, SURFACE_GET_SIZE, slot1, slot2);
    VCALL(self, SURFACE_CREATE, *slot1, *slot2, 0, 0);
    return 0;
}
