#include "../types/sound.h"

/* Moves a shared reference passed by value into the sound's source */
GAME_FN(0x55e0b0, THISCALL, uint32_t, Sound_SetSource,
        (Sound *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    /* arg1..arg4 are the reference itself: it can be on the same ring, so it's read again after each write */
    volatile SharedRef *given = STACK_ARGS(SharedRef, 0);
    volatile SharedRef *source = &self->source;
    uint32_t next;
    uint32_t obj;

    if (source != given) {
        uint32_t vtbl = source->vtbl;
        CALL_THIS(((uint32_t *)vtbl)[1], (uint32_t *)source);
        next = (uint32_t)given->next;
        if (next != 0) {
            source->next = (SharedRef *)given;
            uint32_t prev = (uint32_t)given->prev;
            source->prev = (SharedRef *)prev;
            ((uint32_t *)prev)[2] = (uint32_t)source;
            next = (uint32_t)given->next;
            given->prev = (SharedRef *)source;
        }
        obj = (uint32_t)given->obj;
        source->obj = (void *)obj;
    } else {
        obj = (uint32_t)given->obj;
        next = (uint32_t)given->next;
    }

    given->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (next != 0) {
        if (next == (uint32_t)given) {
            if (obj != 0)
                return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
        } else {
            *(volatile uint32_t *)(next + 0xc) = (uint32_t)given->prev;
            uint32_t prev = (uint32_t)given->prev;
            next = (uint32_t)given->next;
            *(volatile uint32_t *)(prev + 8) = next;
        }
    }
    return next;
}
