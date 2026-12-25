#include "../pictures.h"
#include "../types/surface.h"
#include "../types/transition.h"

/* Makes sure the transition's two 800x600 work surfaces exist, then draws or clears the screen
 * depending on the fade level and the mode flag. */
GAME_FN(0x4248a0, CDECLCALL, uint32_t, Transition_DrawProgress,
        (Surface *screen, Transition *trans, Surface *picture, int32_t level, uint32_t flags))
{
    uint32_t rect[4];
    uint32_t mode = flags & 0xff;
    Surface *front;
    Surface *back;

    if (trans->pictures[1].obj == NULL) {
        SharedRef *ref = &trans->pictures[1];
        uint32_t made = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (made != 0) {
            ref->obj = (void *)(uintptr_t)made;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL(trans->pictures[1].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)trans->pictures[1].obj)->keep_pixels = 1;
    }
    front = (Surface *)trans->pictures[1].obj;

    if (trans->pictures[2].obj == NULL) {
        SharedRef *ref = &trans->pictures[2];
        uint32_t made = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (made != 0) {
            ref->obj = (void *)(uintptr_t)made;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL(trans->pictures[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)trans->pictures[2].obj)->keep_pixels = 1;
    }
    back = (Surface *)trans->pictures[2].obj;

    if (level <= 0) {
        if (mode != 0)
            VCALL(front, SURFACE_FILL_RECT, 0);
        return VCALL(screen, SURFACE_FILL_RECT, 0);
    }
    if (level >= 0x100) {
        if (mode != 0)
            VCALL(front, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
        return VCALL(screen, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
    }
    if (mode == 0) {
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = 800;
        rect[3] = 300;
        VCALL(back, SURFACE_DRAW, picture, 0, 0, 0, 0, 0);
        CALL(Surface_FadeRect, back, level, rect);
    } else {
        rect[0] = 0;
        rect[1] = 300;
        rect[2] = 800;
        rect[3] = 600;
        CALL(Surface_FadeRect, back, level, rect);
        VCALL(front, SURFACE_DRAW, back, 0, 0, 0, 0, 0);
    }
    return VCALL(screen, SURFACE_DRAW, front, 0, 0, 0, 0, 0);
}
