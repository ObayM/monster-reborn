#include "../types/std.h"

/* init a shared ref for a card view: sets vtable and obj, then links it to itself or leaves it detached */
GAME_FN(0x41e960, THISCALL, SharedRef *, SharedRef_InitCardView, (SharedRef *self, void *obj, uint32_t shared)) {
    self->obj = obj;
    self->vtbl = ADDR(CardViewRef_Vtable);
    if ((uint8_t)shared != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
