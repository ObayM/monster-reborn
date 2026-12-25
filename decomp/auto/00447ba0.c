#include "../types/button.h"

/* fills in a reference node and links it at the end of the input ring, or starts an empty one */
GAME_FN(0x447ba0, THISCALL, uint8_t *, Button_GetInput, (Button *self, SharedRef *node)) {
    SharedRef *input = &self->input;

    node->vtbl = ADDR(InputRef_Vtable);

    if (input->next) {
        node->next = input;
        node->prev = input->prev;
        input->prev->next = node;
        input->prev = node;
    } else {
        node->next = NULL;
        node->prev = NULL;
    }
    node->obj = input->obj;

    return (uint8_t *)node;
}
