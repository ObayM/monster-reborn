#include "../types/bust_up.h"
#include "../types/game.h"

/* draws the trial panel's bust up onto the game's shared 800x600 surface, creating it first, and ends the panel once its time is up */
GAME_FN(0x417db0, THISCALL, void, TrialPanel_Draw, (TrialPanel *self, void *arg)) {
    Game *game = Game_Instance;

    /* the surface lives in the stage's third layer, made the first time it is asked for */
    if (game->stage.layers[2].obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        SharedRef *ref = &game->stage.layers[2];
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref, 0), 4), ref);
        if (surface != 0) {
            ref->obj = (void *)(uintptr_t)surface;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL((Surface *)game->stage.layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)game->stage.layers[2].obj)->keep_pixels = 1;
    }

    Surface *surface = game->stage.layers[2].obj;
    VCALL(arg, BUSTUP_DRAW, surface, 0, 0, 0, 0, 0);

    if (self->time >= 0x300) {
        self->active = 0;
        uint32_t transition = DuelTransition_Instance;
        if (transition != 0) {
            FIELD(uint8_t, (void *)(uintptr_t)transition, 5) = 0;
        }
    }
}
