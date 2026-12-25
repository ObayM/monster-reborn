#include "../types/popup.h"

/* makes a shared ref that sits on the game's ring of mouse users */
GAME_FN(0x41c190, THISCALL, uint32_t, Control_GetMouse, (Control *self, SharedRef *out)) {
    SharedRef *game = &self->game;
    out->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        out->next = game;
        out->prev = game->prev;
        game->prev->next = out;
        game->prev = out;
        out->obj = game->obj;
        return (uint32_t)out;
    }
    out->next = NULL;
    out->prev = NULL;
    out->obj = game->obj;
    return (uint32_t)out;
}
