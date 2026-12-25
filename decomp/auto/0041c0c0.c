#include "../types/popup.h"

/* takes over the mouse shared ref passed by value into this->game, letting go of the old one */
GAME_FN(0x41c0c0, THISCALL, void, Control_SetMouse, (Control *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *ref = STACK_ARGS(SharedRef, 0);   /* the shared ref passed by value */
    SharedRef *game = &self->game;
    SharedRef *next;
    void *obj;

    CALL_THIS((*(uint32_t **)self)[0x28 / 4], self);

    if (game != ref) {
        CALL_THIS((*(uint32_t **)game)[1], game);
        next = ref->next;
        if (next != NULL) {
            game->next = ref;
            SharedRef *prev = ref->prev;
            game->prev = prev;
            prev->next = game;
            next = ref->next;
            ref->prev = game;
        }
        obj = ref->obj;
        game->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }
    ref->vtbl = ADDR(MouseRef_Vtable);

    if (next == NULL)
        return;
    if (next == ref) {
        if (obj != NULL)
            CALL_THIS((*(uint32_t **)obj)[0x24 / 4], obj, 1);
    } else {
        next->prev = ref->prev;
        ref->prev->next = ref->next;
    }
}
