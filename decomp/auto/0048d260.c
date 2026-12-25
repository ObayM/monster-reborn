#include "../types/game.h"
#include "../types/tutorial.h"

/* draws the dimming layer once the duel transition is ready, creating its surface on first use */
GAME_FN(0x48d260, THISCALL, void, Spotlight_Draw, (Spotlight *self, uint32_t *drawer)) {
    if (self->shown != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;

        if (FIELD(uint8_t, transition, 4) == 1 && FIELD(uint32_t, transition, 0xc) == 0x100) {
            Game *game = Game_Instance;
            SharedRef *layer = &game->stage.layers[2];

            if (layer->obj == NULL) {
                uint32_t made = CALL(Surface_MakeNew);

                VCALL(layer, 4);
                if (made != 0) {
                    layer->obj = (void *)made;
                    layer->next = layer->prev = layer;
                }
                Surface *surface = (Surface *)layer->obj;
                VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
                surface = (Surface *)layer->obj;
                surface->keep_pixels = 1;
            }
            Surface *surface = (Surface *)layer->obj;
            VCALL(drawer, SCREEN_OBJECT_DRAW, surface, 0, 0, 0, 0, 0);
        }
    }
    self->shown = self->wanted;
}
