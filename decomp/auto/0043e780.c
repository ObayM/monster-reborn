#include "../types/popup.h"

/* lets go of a local SharedRef copy: unlink it from the ring, or delete the object if it was the only user */
static void LocalRef_Release(SharedRef *ref)
{
    ref->vtbl = ADDR(MouseRef_Vtable);
    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL) {
                CALL_THIS((*(uint32_t **)ref->obj)[9], ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
    }
}

/* grows hover_time while the pointer is on the button and presses it when the game asks for it */
GAME_FN(0x43e780, THISCALL, uint8_t, DialogButton_Update, (DialogButton *self))
{
    int32_t hover = 0;
    if ((VCALL(self, 0x2c) & 0xff) != 0) {
        hover = self->hover_time + 1;
        if (hover > 0xff) hover = 0xff;
    }
    self->hover_time = hover;
    if (hover == 0) {
        SharedRef ref;
        uint32_t got = VCALL(self, 0x24, &ref);
        void *game = *(void **)(got + 4);
        uint32_t over = VCALL(game, 0x0c);
        LocalRef_Release(&ref);
        if ((over & 0xff) == 0) self->held = 0;
        return 0;
    }
    {
        SharedRef ref;
        uint32_t got = VCALL(self, 0x24, &ref);
        void *game = *(void **)(got + 4);
        uint32_t over = VCALL(game, 0x2c);
        LocalRef_Release(&ref);
        if ((over & 0xff) != 0) self->held = 1;
        if (self->held != 0) {
            got = VCALL(self, 0x24, &ref);
            game = *(void **)(got + 4);
            uint32_t press = VCALL(game, 0x38);
            LocalRef_Release(&ref);
            if ((press & 0xff) != 0) {
                self->held = 0;
                CALL(DialogButton_Press, self);
            }
        }
        got = VCALL(self, 0x24, &ref);
        game = *(void **)(got + 4);
        VCALL(game, 0x18);
        LocalRef_Release(&ref);
        return 1;
    }
}
