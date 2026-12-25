/* Fading out what's on screen */
#include "../types/screen_object.h"
#include "../types/stage.h"
#include "../types/surface.h"

/* what the duel transition tracks that the fade touches: active flag, a hand-shake byte, and two timers */
typedef struct DuelTransition {
    uint32_t vtbl;      /* 0x00 */
    uint8_t active;     /* 0x04 */
    uint8_t notified;   /* 0x05 */
    uint8_t pad[2];
    uint32_t state;     /* 0x08 */
    uint32_t pad2;
    uint32_t step;      /* 0x10 */
} DuelTransition;

/* constructor: sets the vtable and the fade color, and wakes the duel transition up the first time */
GAME_FN(0x458d00, THISCALL, uint32_t *, SceneFade_Construct, (ScreenObject *self)) {
    CALL(ScreenObject_Construct, self, 2);
    self->vtbl = ADDR(SceneFade_Vtable);
    self->layer = 0xffffff00;

    DuelTransition *transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL && transition->active == 0) {
        transition->notified = 1;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->state = 0;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->step = 0x20;
    }
    return (uint32_t *)self;
}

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

GAME_EMPTY_INIT(0x458e10, Ending_StaticInit)
