#include "../types/audio_reader.h"
#include "../types/music.h"

/* what it keeps on the original's stack */
typedef struct OpenFrame {
    uint8_t unused[0x14];
    SharedRef factory;          /* 0x14 */
    String path;                /* 0x24 */
} OpenFrame;

static inline uint32_t Text_Length(const char *text) {
    uint32_t length = 0;
    while (text[length] != 0) length++;
    return length;
}

static inline void Text_Copy(uint32_t to, const char *from, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) ((char *)(uintptr_t)to)[i] = from[i];
}

static inline void Path_Release(uint8_t *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

static inline void *Music_Interface(Music *self) {
    return (void *)(FIELD(uint32_t, self->vbtable, 4) + (uint32_t)self + 0x10);
}

/* Closes the old reader and has the factory open self->path. 0 is fine, 2 an empty path, 3 no reader */
GAME_FN(0x48ffe0, THISCALL, uint32_t, Music_OpenReader, (Music *self)) {
    OpenFrame *frame = (OpenFrame *)(uintptr_t)guest_frame();

    uint32_t blank_length = Text_Length((const char *)ADDR(String_Blank));
    uint32_t differs = CALL(String_CompareSub, &self->path, 0, self->path.length, ADDR(String_Blank), blank_length);
    if (differs == 0 || self->path.length == 0) return 2;
    VCALL(Music_Interface(self), MUSIC_CLOSE);

    /* a copy of the path, for the factory */
    const char *text = String_Text(&self->path);
    frame->path.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &frame->path, 0);
    uint32_t length = Text_Length(text);
    if ((uint8_t)CALL(String_Reserve, &frame->path, length, 1) != 0) {
        Text_Copy((uint32_t)frame->path.text, text, length);
        frame->path.length = length;
        frame->path.text[length] = 0;
    }

    SharedRef *factory = (SharedRef *)VCALL(Music_Interface(self), MUSIC_GET_FACTORY, &frame->factory);
    self->reader = VCALL(factory->obj, 4, &frame->path);
    frame->factory.vtbl = ADDR(AudioFactoryRef_Vtable);
    SHARED_REF_LEAVE(&frame->factory, VCALL(obj, 0, 1))
    frame->factory.vtbl = ADDR(BaseRef_Vtable);
    Path_Release((uint8_t *)frame->path.text);
    uint32_t reader = self->reader;
    String_Reset(&frame->path);

    if (reader == 0) return 3;
    VCALL(reader, READER_SET_LOOPING, self->looping);
    self->total_size = VCALL(self->reader, READER_GET_SIZE);
    if (self->total_size == 0) self->total_size = 0xfffffffe;
    self->bytes_played = 0;
    self->opened = 1;
    return 0;
}
