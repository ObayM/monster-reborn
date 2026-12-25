#include "../types/display.h"

/* Lets go of the surfaces and makes them again, twice for a fullscreen change; 2 means it failed */
GAME_FN(0x4a8c70, THISCALL, uint32_t, Display_ChangeMode, (Display *self, uint32_t fullscreen)) {
    if (self->ddraw.com == 0) return 1;
    CALL(Display_ReleaseSurfaces, self);
    if ((uint8_t)fullscreen != 0)
        CALL(Display_CreateSurfaces, self, self->width, self->height, 1, self->depth);
    CALL(Display_CreateSurfaces, self, self->width, self->height, 0, 0);
    return CALL(Display_FinishModeChange, self) != 0 ? 2 : 0;
}
