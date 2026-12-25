#include "../types/music.h"
#include "../types/music_player.h"

/* releases a circular-list shared pointer at p (obj at +4, next at +8, prev at +0xc) */
static void SharedRef_Release_inl(SharedRef *ref) {
    uint8_t *p = (uint8_t *)ref;
    uint32_t next = FIELD(uint32_t, p, 8);
    if (next != 0) {
        if (next == (uint32_t)p) {
            uint32_t obj = (uint32_t)ref->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, next, 0xc) = prev;
            FIELD(uint32_t, FIELD(uint32_t, p, 0xc), 8) = FIELD(uint32_t, p, 8);
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
}

/* destroys a music player: stops it, closes its music, drops the data and factory references
 * and clears the name */
GAME_FN(0x494fc0, THISCALL, void, MusicPlayer_Destruct, (MusicPlayer *self)) {
    String *name = &self->name;
    const uint8_t *blank = &String_Blank;

    self->vtbl = ADDR(MusicPlayer_Vtable);
    CALL_THIS(MusicPlayer_Vtable[MUSICPLAYER_STOP / 4], self);

    uint32_t len = 0;
    while (blank[len] != 0) len++;

    if ((uint8_t)CALL(String_Reserve, name, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)name->text;
        for (uint32_t i = 0; i < len; i++) dst[i] = blank[i];
        CALL(String_SetLength, name, len);
    }

    {
        uint32_t music = (uint32_t)self->music.ptr;
        VCALL(music, MUSIC_CLOSE);
    }

    self->data.vtbl = ADDR(MusicDataRef_Vtable);
    SharedRef_Release_inl(&self->data);
    self->data.vtbl = ADDR(BaseRef_Vtable);

    char *text = name->text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    String_Reset(name);

    self->factory.vtbl = ADDR(AudioFactoryRef_Vtable);
    SharedRef_Release_inl(&self->factory);
    self->factory.vtbl = ADDR(BaseRef_Vtable);

    if (self->music.owns != 0) {
        void *music = self->music.ptr;
        if (music != NULL) {
            VCALL(music, MUSIC_DELETE, 1);
        }
    }
    self->vtbl = ADDR(MovieBase_Vtable);
}
