#include "../types/panel.h"

/* adds a value to the panel's button list, wrapped in a freshly allocated node */
GAME_FN(0x4615d0, THISCALL, void, Panel_AddButton, (Panel *self, uint32_t value)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 4);
    if (node) {
        *node = value;
        CALL(Vector_PushNumberRef, &self->buttons, (uint32_t)node);
        return;
    }
    CALL(Vector_PushNumberRef, &self->buttons, 0);
}
