#include "../types/direct_input.h"
#include "../types/sound.h"

/* constructor: resets the fields, shares the global DirectSound singleton, joins the sound set
 * and hangs an AudioReaderFactory onto the source ring */
GAME_FN(0x55de50, THISCALL, uint32_t, Sound_Construct, (Sound *self)) {
    SharedRef *source = &self->source;

    self->name.alloc = 0;
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    source->obj = NULL;
    source->vtbl = ADDR(AudioFactoryRef_Vtable);
    source->prev = NULL;
    source->next = NULL;
    self->vtbl = ADDR(Sound_Vtable);

    uint32_t users = DirectSound_Users;
    DirectSound_Users = users + 1;
    if (users == 0) {
        if (DirectSound_Owned != 0) {
            DirectSound *old = (DirectSound *)CALL(OwnedPtr_Detach, ADDR(DirectSound_Owned));
            if (old != NULL)
                VCALL(old, 4, 1);
        } else {
            DirectSound_Owned = 0;
            DirectSound_Object = 0;
        }
        DirectSound *object = (DirectSound *)CALL(Mem_Alloc, sizeof(DirectSound));
        if (object != 0)
            object = (DirectSound *)CALL(DirectSound_Construct, object);
        DirectSound_Object = (uint32_t)object;
        DirectSound_Owned = 1;
    }

    self->buffer = 0;
    self->delay = 0;
    self->bytes_per_second = 0;

    uint32_t key = (uint32_t)self;
    uint32_t outbuf[2];
    CALL(SoundSet_Insert, &Sound_Set, outbuf, &key);

    VCALL(source, 4);

    uint32_t *factory = (uint32_t *)CALL(Mem_Alloc, 4);
    if (factory != NULL)
        *factory = ADDR(AudioReaderFactory_Vtable);
    source->obj = (void *)factory;
    source->prev = source;
    source->next = source;

    self->looping = 0;
    return (uint32_t)self;
}
