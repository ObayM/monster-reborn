#include "../types/direct_input.h"
#include "../types/music.h"

/* allocates a stream buffer, and on the first user also (re)creates the shared DirectSound object */
GAME_FN(0x48fb00, CDECLCALL, uint32_t, StreamBuffer_Create, (uint32_t device, uint32_t reader)) {
    StreamBuffer *stream = (StreamBuffer *)CALL(Mem_Alloc, sizeof(StreamBuffer));
    if (stream == NULL) {
        return 0;
    }
    stream->device = device;
    stream->buffer = 0;
    stream->reader = reader;
    stream->vtbl = ADDR(StreamBuffer_Vtable);

    if (DirectSound_Users++ == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned != 0) {
            DirectSound *old = (DirectSound *)DirectSound_Object;
            DirectSound_Object = 0;
            if (old != NULL) {
                uint32_t *vtbl = (uint32_t *)old->vtbl;
                CALL_THIS(vtbl[1], old, 1);
            }
        } else {
            DirectSound_Object = 0;
        }
        uint32_t sound = CALL(Mem_Alloc, sizeof(DirectSound));
        DirectSound_Object = sound != 0 ? CALL(DirectSound_Construct, sound) : 0;
        DirectSound_Owned = 1;
    }
    stream->pending = 0;
    stream->offset = 0;
    stream->unknown_18 = 0;
    stream->size = 0;
    return (uint32_t)stream;
}
