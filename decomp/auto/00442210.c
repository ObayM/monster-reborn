#include "../types/dialogs.h"

/* the dialog stays busy until its chosen_time counter reaches 16 */
GAME_FN(0x442210, THISCALL, uint32_t, TypeDialog_IsIdle, (TypeDialog *self)) {
    return (uint32_t)(self->chosen_time >= 0x10);
}
