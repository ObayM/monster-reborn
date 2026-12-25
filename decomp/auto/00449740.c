#include "../types/field_view.h"

/* Records the new terrain and starts the fade that swaps the background picture */
GAME_FN(0x449740, THISCALL, void, FieldView_SetTerrain, (FieldView *self, uint32_t terrain)) {
    if (self->next_terrain != terrain) {
        self->next_terrain = terrain;
        self->time = 0;
        self->fade.terrain = terrain;
        self->fade.time = 0;
        self->fade.active = 1;
        CALL(Sound_Play, 0x10000012, 0);
    }
}
