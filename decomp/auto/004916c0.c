#include "../types/audio_reader.h"

/* scalar deleting destructor: restores the vtables, closes the source and the ACM stream, frees the buffers */
GAME_FN(0x4916c0, THISCALL, uint32_t, AcmReader_Delete, (uint32_t self, uint32_t flags)) {
    AcmReader *reader = (AcmReader *)((uint8_t *)self - *(uint32_t *)(self - 4u) - 0x40u);

    uint32_t *vbtable = (uint32_t *)reader->vbtable;
    *(uint32_t *)((uint8_t *)reader + vbtable[1]) = ADDR(AcmReader_Vtable);

    vbtable = (uint32_t *)reader->vbtable;
    uint32_t offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + offset - 4) = offset - 0x40;

    if (reader->source != 0) {
        uint32_t source = reader->source;
        uint32_t vtable = *(uint32_t *)source;
        CALL_THIS(*(uint32_t *)(vtable + 8), source, 1);
    }

    uint32_t stream = reader->acm_stream;
    if (stream != 0) {
        CALL_STD(0x5cff24, stream, 0);
    }

    uint32_t global_free = IMPORT(GlobalFree);
    if (reader->input != 0) {
        CALL_STD(global_free, reader->input);
    }
    if (reader->output != 0) {
        CALL_STD(global_free, reader->output);
    }

    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    if (flags & 1) {
        CALL(Mem_Free, reader);
    }
    return (uint32_t)reader;
}
