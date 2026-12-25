#include "../types/card_info.h"

/* lets go of the reference a control holds to the game: unhook it from the ring, delete the game when this was the last one */
static void Control_ReleaseGame(Control *control) {
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        if (game->next == game) {
            void *obj = game->obj;
            if (obj != NULL) {
                VCALL(obj, 0x24, 1);
            }
        } else {
            game->next->prev = game->prev;
            game->prev->next = game->next;
        }
        game->prev = NULL;
        game->next = NULL;
    }
    game->obj = NULL;
    game->vtbl = ADDR(BaseRef_Vtable);
}

/* destructor of the detail panel's scroll bar */
GAME_FN(0x41c450, THISCALL, void, DetailScrollBar_Destruct, (DetailScrollBar *self)) {
    Control_ReleaseGame(&self->control);
}
