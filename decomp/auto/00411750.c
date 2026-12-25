#include "../types/stage.h"
#include "../types/surface.h"

/* returns the lazily created surface of layer slot idx, creating and initializing it at 800x600 on first use */
GAME_FN(0x411750, THISCALL, uint32_t, Stage_GetLayer, (Stage *stage, uint32_t idx)) {
    SharedRef *layer = &stage->layers[idx];
    if (layer->obj != NULL) return (uint32_t)layer->obj;

    Surface *made = (Surface *)CALL(Surface_MakeNew);
    VCALL(layer, 4);
    if (made != NULL) {
        layer->obj = made;
        layer->prev = layer;
        layer->next = layer;
    }
    Surface *surface = (Surface *)layer->obj;
    VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
    ((Surface *)layer->obj)->keep_pixels = 1;
    return (uint32_t)layer->obj;
}
