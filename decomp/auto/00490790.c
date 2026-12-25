#include "../types/music.h"

/* Music destructor: unprepares, releases its DirectSound buffer, reader and stream buffer, drops the
 * audio factory reference and the shared DirectSound object, then destroys the thread base */
GAME_FN(0x490790, THISCALL, uint32_t, Music_Destruct, (Music *self)) {
    uint8_t *base = (uint8_t *)self;
    SharedRef *factory = &self->factory;
    int32_t off;
    uint32_t obj;
    uint8_t owned;

    self->vtbl = ADDR(Music_ThreadVtable);
    off = FIELD(int32_t, self->vbtable, 4);
    FIELD(uint32_t, base + off, 0x10) = ADDR(Music_Vtable);
    off = FIELD(int32_t, self->vbtable, 4);
    FIELD(uint32_t, base + off, 0xc) = (uint32_t)(off - 0x5c);
    off = FIELD(int32_t, self->vbtable, 4);
    uint8_t *virtual_base = base + off + 0x10;
    VCALL(virtual_base, MUSIC_STOP, 0);

    obj = self->dsound_buffer;
    if (obj != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8), obj);
        self->dsound_buffer = 0;
    }

    obj = self->reader;
    if (obj != 0) {
        VCALL(obj, 4);
        self->reader = 0;
    }

    obj = (uint32_t)self->stream;
    if (obj != 0) {
        VCALL(obj, STREAMBUFFER_DELETE, 1);
        self->stream = NULL;
    }

    self->prepared = 0;
    self->opened = 0;

    if (--DirectSound_Users == 0) {
        owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned == 0) {
            DirectSound_Object = 0;
        } else {
            uint32_t sound = DirectSound_Object;
            DirectSound_Object = 0;
            if (sound != 0) {
                VCALL(sound, 4, 1);
            }
        }
    }

    char *text = self->path.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(&self->path);

    factory->vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_LEAVE(factory,
        VCALL(obj, 0, 1);
    )
    factory->vtbl = ADDR(BaseRef_Vtable);
    return CALL(Thread_Destroy, (uint32_t *)self);
}
