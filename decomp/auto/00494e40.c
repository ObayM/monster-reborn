#include "../types/music_player.h"

/* Joins the player's factory reference with the caller's copy, hands a fresh copy of it to the
 * Music object, and lets go of the caller's copy. */
GAME_FN(0x494e40, THISCALL, void, MusicPlayer_SetFactory, (MusicPlayer *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t handoff[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    /* the caller passed the new factory reference by value; its four words sit in the stack frame */
    volatile uint32_t *caller = (volatile uint32_t *)(frame + 0x20);
    volatile uint32_t *temp = handoff;
    SharedRef *factory = &self->factory;

    if (factory != (SharedRef *)caller) {
        /* let go of the factory the player held before, then take over the caller's ring slot */
        uint32_t vtbl = factory->vtbl;
        CALL_THIS(*(uint32_t *)(vtbl + 4), factory);

        if (caller[2] != 0) {
            factory->next = (SharedRef *)caller;
            SharedRef *prev = (SharedRef *)caller[3];
            factory->prev = prev;
            prev->next = factory;
            caller[3] = (uint32_t)factory;
        }
        factory->obj = (void *)caller[1];
    }

    /* a temporary reference to hand over; the game also leaves its address in the frame slot */
    *(volatile uint32_t *)(frame + 0xc) = (uint32_t)temp;
    temp[0] = ADDR(AudioFactoryRef_Vtable);
    if (factory->next != NULL) {
        temp[2] = (uint32_t)factory;
        SharedRef *prev = factory->prev;
        temp[3] = (uint32_t)prev;
        prev->next = (SharedRef *)temp;
        factory->prev = (SharedRef *)temp;
    } else {
        temp[2] = 0;
        temp[3] = 0;
    }
    temp[1] = (uint32_t)factory->obj;

    {
        uint32_t music = CALL(SharedRef_GetObject, &self->music);
        uint32_t vtbl = *(uint32_t *)music;
        /* slot 0x34 of the Music object's own vtable */
        CALL_THIS(*(uint32_t *)(vtbl + 0x34), (uint8_t *)music,
                  temp[0], temp[1], temp[2], temp[3]);
    }

    /* the caller's copy of the reference goes away */
    caller[0] = ADDR(AudioFactoryRef_Vtable);
    {
        SharedRef *next = (SharedRef *)caller[2];
        if (next != NULL) {
            if (next == (SharedRef *)caller) {
                uint32_t obj = caller[1];
                if (obj != 0) {
                    uint32_t vtbl = *(uint32_t *)obj;
                    CALL_THIS(*(uint32_t *)vtbl, (uint8_t *)obj, 1);
                }
            } else {
                /* caller is volatile, so its words are read again here just as the original does */
                SharedRef *prev = (SharedRef *)caller[3];
                next->prev = prev;
                prev = (SharedRef *)caller[3];
                next = (SharedRef *)caller[2];
                prev->next = next;
            }
        }
    }
}
