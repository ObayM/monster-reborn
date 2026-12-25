#include "../types/asset_list.h"
#include "../types/bust_up.h"
#include "../types/game.h"

/* Draws the panel's picture onto the third layer of the stage while the time is 0, then moves the time on. */
GAME_FN(0x417cf0, THISCALL, uint32_t, TrialPanel_Update, (TrialPanel *self)) {
    Game *game = Game_Instance;
    Stage *stage = &game->stage;
    if (stage->layers[2].obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        uint8_t *layer = (uint8_t *)&stage->layers[2];
        VCALL(layer, 4);
        if (surface != 0) {
            FIELD(uint32_t, layer, 4) = surface;
            FIELD(uint8_t *, layer, 0xc) = layer;
            FIELD(uint8_t *, layer, 8) = layer;
        }
        VCALL(stage->layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)stage->layers[2].obj)->keep_pixels = 1;
    }

    uint32_t time = self->time;
    void *backdrop = stage->layers[2].obj;
    if (time == 0) {
        void *loader = self->pictures.list.ref.obj;
        uint32_t *index = (uint32_t *)(guest_frame() + 0xc);
        *index = 0;
        VCALL(loader, 0, index);
        VCALL(&self->pictures, ASSETLIST_USE, *index, 0xffffffff);
        FIELD(uint32_t *, self, 0x3c)[*index] = 0;
        void *shown = ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;
        VCALL(backdrop, SURFACE_DRAW, shown, 0, 0, 0, 0, 0);
    }

    time = self->time + 4;
    self->time = time;
    return time;
}
