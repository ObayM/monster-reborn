#include "../types/audio_reader.h"

/* how far the AudioReader base sits from the start of the reader, as its vbtable says */
static inline uint32_t Base_Offset(volatile DShowReader *reader) {
    return *(volatile uint32_t *)(reader->vbtable + 4);
}

/* A new DirectShow reader. Without a stream of the caller's it sets DirectShow up itself */
GAME_FN(0x491b60, CDECLCALL, uint32_t, DShowReader_Create, (uint32_t stream)) {
    uint32_t object = CALL(Mem_Alloc, sizeof(DShowReader));
    if (object == 0) return 0;
    volatile DShowReader *reader = (volatile DShowReader *)(uintptr_t)object;

    reader->vbtable = ADDR(DShowReader_Vbtable);
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    FIELD(volatile uint32_t, object, Base_Offset(reader)) = ADDR(DShowReader_Vtable);
    uint32_t base = Base_Offset(reader);
    FIELD(volatile uint32_t, object, base - 4) = base - 0x3c;

    reader->stream_1c = 0;
    reader->media_stream = 0;
    reader->multimedia_stream = 0;
    reader->com_24 = 0;
    reader->audio_stream = 0;
    reader->audio_data = 0;
    reader->sample = 0;

    uint32_t out = (uint32_t)&reader->multimedia_stream;
    if (stream == 0) {
        if ((uint8_t)CALL(DShowReader_CreateStream, object) != 0) goto done;
        /* the message to throw, in its place on the original's stack */
        uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
        *(volatile uint32_t *)slot = STR(0x5ec8f8, "InitDirectShow Failed");
        out = CALL(Crt_ThrowException, (uint32_t)slot, ADDR(DShow_ThrowInfo));
    }

    uint32_t vtbl = *(volatile uint32_t *)stream;
    CALL_STD(((uint32_t *)vtbl)[0], stream, ADDR(Movie_IidIMediaStream), out);      /* QueryInterface */
    reader->stream_1c = stream;
    vtbl = *(volatile uint32_t *)stream;
    CALL_STD(((uint32_t *)vtbl)[1], stream);                                        /* AddRef */
    CALL(DShowReader_Open, object + 0x3c, 0);

done:
    FIELD(volatile uint8_t, object, offsetof(DShowReader, looping)) = 1;
    return object + Base_Offset(reader);
}
