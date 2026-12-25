#include "../types/music.h"

/* allocates the music player, sets up the shared DirectSound object on first use,
 * and returns the pointer to the Music interface */
GAME_FN(0x490550, CDECLCALL, uint32_t, Music_Create, (void)) {
    volatile uint32_t stack_pad = 0;
    Music *music = (Music *)CALL(Mem_Alloc, 0x70);
    if (music == NULL) {
        return 0;
    }

    music->vbtable = ADDR(Music_Vbtable);
    music->base_vtbl = ADDR(Music_BaseVtable);
    CALL(Thread_Init, music);

    SharedRef *factory = &music->factory;
    factory->obj = NULL;
    factory->vtbl = ADDR(AudioFactoryRef_Vtable);
    factory->prev = NULL;
    factory->next = NULL;

    music->path.alloc = 0;
    CALL(String_Tidy, &music->path, 0);

    /* read the vbtable before overwriting the thread vtable, and read it again afterwards */
    uint32_t *vbtable = (uint32_t *)music->vbtable;
    music->vtbl = ADDR(Music_ThreadVtable);
    uint32_t vbase_offset = vbtable[1];
    FIELD(uint32_t, vbase_offset + (uint32_t)music, 0x10) = ADDR(Music_Vtable);
    vbase_offset = ((uint32_t *)music->vbtable)[1];
    FIELD(uint32_t, vbase_offset + (uint32_t)music, 0xc) = vbase_offset - 0x5c;

    /* the first user owns the shared DirectSound object */
    if (DirectSound_Users++ == 0) {
        if (DirectSound_Owned == 0) {
            DirectSound_Owned = 0;
            DirectSound_Object = 0;
        } else {
            uint32_t old = CALL(OwnedPtr_Detach, ADDR(DirectSound_Owned));
            if (old != 0) {
                VCALL(old, 4, 1);
            }
        }
        uint32_t sound = CALL(Mem_Alloc, 0x18);
        if (sound != 0) {
            sound = CALL(DirectSound_Construct, sound);
        }
        DirectSound_Object = sound;
        DirectSound_Owned = 1;
    }
    (void)stack_pad;

    uint32_t device = DirectSound_Object;
    music->opened = 0;
    music->device = device;
    music->looping = 1;
    music->dsound_buffer = 0;
    music->stream = NULL;
    music->last_cursor = 0;
    music->buffer_ms = 4;
    music->reader = 0;
    music->bytes_played = 0;
    music->prepared = 0;
    music->total_size = 0xfffffffe;
    music->start_ms = 0;

    VCALL(factory, 4);

    uint32_t reader_factory = CALL(Mem_Alloc, 4);
    if (reader_factory != 0) {
        FIELD(uint32_t, reader_factory, 0) = ADDR(AudioReaderFactory_Vtable);
    }
    factory->obj = (void *)reader_factory;
    factory->prev = factory;
    factory->next = factory;

    music->event = 0;
    music->volume = 0;

    uint32_t return_offset = ((uint32_t *)music->vbtable)[1];
    return (uint32_t)music + return_offset + 0x10;
}
