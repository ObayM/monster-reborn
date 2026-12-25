#include "../types/bust_up.h"
#include "../types/game.h"

/* draws the trial panel's bust up onto the game's shared 800x600 surface, creating it first, and ends the panel once its time is up */
GAME_FN(0x417db0, THISCALL, void, TrialPanel_Draw, (TrialPanel *self, void *arg)) {
    Game *game = Game_Instance;

    if (FIELD(uint32_t, game, 0x3b4) == 0) {
        uint32_t surface = CALL(Surface_MakeNew);
        uint32_t holder_vtbl = FIELD(uint32_t, game, 0x3b0);
        uint32_t holder = (uint32_t)(uintptr_t)&FIELD(uint32_t, game, 0x3b0);
        CALL_THIS(*(uint32_t *)(uintptr_t)(holder_vtbl + 4), holder);
        if (surface != 0) {
            FIELD(uint32_t, game, 0x3b4) = surface;
            FIELD(uint32_t, game, 0x3bc) = holder;
            FIELD(uint32_t, game, 0x3b8) = holder;
        }
        Surface *surf = (Surface *)(uintptr_t)FIELD(uint32_t, game, 0x3b4);
        VCALL(surf, SURFACE_CREATE_CLEARED, 800, 600, 0);
        surf = (Surface *)(uintptr_t)FIELD(uint32_t, game, 0x3b4);
        surf->keep_pixels = 1;
    }

    uint32_t surface = FIELD(uint32_t, game, 0x3b4);
    VCALL(arg, BUSTUP_DRAW, surface, 0, 0, 0, 0, 0);

    if (self->time >= 0x300) {
        self->active = 0;
        uint32_t transition = DuelTransition_Instance;
        if (transition != 0) {
            FIELD(uint8_t, (void *)(uintptr_t)transition, 5) = 0;
        }
    }
}
