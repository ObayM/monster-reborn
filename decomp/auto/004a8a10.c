#include "../types/display.h"

/* marks the surfaces as lost, and if DirectDraw exists, releases the staging and primary surfaces and the clipper */
GAME_FN(0x4a8a10, THISCALL, void, Display_ReleaseSurfaces, (Display *self)) {
    self->changing_mode = 1;
    self->mode_was_changed = 0;
    if (self->ddraw.com != 0) {
        VCALL(&self->staging, SURFACE_RELEASE);
        CALL(Clipper_Release, &self->clipper);
        VCALL(&self->primary, SURFACE_RELEASE);
        if (self->fullscreen) {
            uint32_t ddraw = self->ddraw.com;
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x50), ddraw, self->window, 8);
            ddraw = self->ddraw.com;
            CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x4c), ddraw);
        }
    }
}
