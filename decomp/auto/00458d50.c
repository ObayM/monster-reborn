#include "../types/stage.h"
#include "../types/surface.h"

/* draws the fade over the given surface, creating its 800x600 layer the first time */
GAME_FN(0x458d50, STDCALL, uint32_t, SceneFade_Draw, (Surface *target)) {
    Stage *stage = (Stage *)((uint8_t *)(uintptr_t)(uint32_t)Game_Instance + 0x38c);
    SharedRef *layer = &stage->layers[2];

    if (layer->obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (surface != 0) {
            layer->obj = (void *)(uintptr_t)surface;
            layer->prev = layer;
            layer->next = layer;
        }
        Surface *fade = (Surface *)layer->obj;
        VCALL(fade, SURFACE_CREATE_CLEARED, 800, 600, 0);
        fade = (Surface *)layer->obj;
        fade->keep_pixels = 1;
    }
    return VCALL(target, SURFACE_DRAW, layer->obj, 0, 0, 0, 0, 0);
}
