#include "../types/lan_screen.h"

/* shared reference that unlinks itself from the ring of holders; the last one destroys the LanGame */
GAME_FN(0x421eb0, THISCALL, void, SharedRef_DestructLanGame, (SharedRef *self)) {
    self->vtbl = ADDR(LanGameRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            LanGame *game = (LanGame *)self->obj;
            if (game != NULL) {
                *(uint32_t *)game->text_sprite = (ADDR(TextLayoutRef_BaseVtable) + 0x30);  /* the text sprite's vtable */
                CALL(Font_Destruct, game->text_sprite + 0x80);
                CALL(Surface_Destruct, game->text_sprite);
                char *text = game->name.text;
                if (text != NULL) {
                    uint8_t *users = (uint8_t *)text - 1;
                    uint8_t sharing = *users;
                    if (sharing == 0 || sharing == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        *users = sharing - 1;
                    }
                }
                game->name.text = NULL;
                game->name.length = 0;
                game->name.room = 0;
                CALL(Mem_Free, game);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
