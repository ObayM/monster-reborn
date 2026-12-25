#include "../types/lan_screen.h"

/* lets go of a LanGame, or just unlinks from the ring while others still hold it */
GAME_FN(0x421fb0, THISCALL, void, SharedRef_ReleaseLanGame, (SharedRef *self)) {
    if (self->next == NULL) {
        self->obj = NULL;
        return;
    }
    if (self->next == self) {
        LanGame *game = (LanGame *)self->obj;
        if (game != NULL) {
            CALL(LanGame_Destruct, game);
            CALL(Mem_Free, game);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        self->next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
