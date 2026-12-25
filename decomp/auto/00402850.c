#include "../types/std.h"

/* releases a reference-counted string buffer and clears the owning fields */
GAME_FN(0x402850, THISCALL, void, String_Tidy, (String *self, uint8_t release)) {
    if (release != 0) {
        uint8_t *text = (uint8_t *)self->text;
        if (text != NULL) {
            uint8_t users = text[-1];
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, text - 1);
            } else {
                text[-1] = (uint8_t)(users - 1);
            }
        }
    }
    self->text = NULL;
    self->length = 0;
    self->room = 0;
}
