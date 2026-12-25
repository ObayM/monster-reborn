#include "../types/font.h"

/* sets the vtable, releases the two refcounted string buffers and clears them */
GAME_FN(0x544a40, THISCALL, void, Font_Destruct, (Font *self)) {
    char *text;
    uint8_t *users;
    uint8_t count;

    self->unknown_00 = ADDR(Font_Vtable);

    text = self->face.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->face);

    text = self->text.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->text);
}
