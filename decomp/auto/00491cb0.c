#include "../types/audio_reader.h"

/* releases a COM interface pointer through the Release slot of its vtable and clears the field */
static void ReleaseComField(uint32_t *field) {
    uint32_t pointer = *field;
    if (pointer != 0) {
        CALL_STD(*(uint32_t *)(*(uint32_t *)pointer + 8), pointer);
        *field = 0;
    }
}

/* scalar deleting destructor: walks from the AudioReader base subobject back to the DShowReader
 * and releases its COM members */
GAME_FN(0x491cb0, THISCALL, uint32_t, DShowReader_Delete, (uint8_t *self, uint32_t flags)) {
    /* self points at the base subobject; the vtordisp in front of it leads back to the complete object */
    uint32_t adjusted = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    uint8_t *obj = (uint8_t *)(uintptr_t)(adjusted - 0x3c);
    DShowReader *reader = (DShowReader *)obj;

    uint32_t vbptr = *(uint32_t *)obj;
    uint32_t vbase_off = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off) = ADDR(DShowReader_Vtable);
    vbptr = *(uint32_t *)obj;
    vbase_off = *(uint32_t *)(vbptr + 4);
    *(uint32_t *)(obj + vbase_off - 4) = vbase_off - 0x3c;

    /* the stream interface is released unconditionally, through vtable slot 0x1c */
    uint32_t stream = reader->stream_1c;
    CALL_STD(*(uint32_t *)(*(uint32_t *)stream + 0x1c), stream, 0);

    ReleaseComField(&reader->multimedia_stream);
    ReleaseComField(&reader->stream_1c);
    ReleaseComField(&reader->media_stream);
    ReleaseComField(&reader->audio_stream);
    ReleaseComField(&reader->audio_data);
    ReleaseComField(&reader->com_24);
    ReleaseComField(&reader->sample);

    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    if (flags & 1) {
        CALL(Mem_Free, obj);
    }
    return (uint32_t)(uintptr_t)obj;
}
