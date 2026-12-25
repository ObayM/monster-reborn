#include "../types/audio_reader.h"

/* Builds an AcmReader: the base subobject sits at the end, where its vbtable says. */
GAME_FN(0x4915c0, CDECLCALL, uint32_t, AcmReader_Create, (void)) {
    AcmReader *reader = (AcmReader *)CALL(Mem_Alloc, sizeof(AcmReader));
    if (reader == NULL) {
        return 0;
    }
    reader->vbtable = ADDR(AcmReader_Vbtable);
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);

    uint32_t *vbtable = (uint32_t *)reader->vbtable;
    uint32_t base_offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + base_offset) = ADDR(AcmReader_Vtable);
    vbtable = (uint32_t *)reader->vbtable;
    base_offset = vbtable[1];
    *(uint32_t *)((uint8_t *)reader + base_offset - 4) = base_offset - 0x40;

    reader->source_format = NULL;
    /* the WaveFormat at 0x08, zeroed with the constructor's own widths */
    *(uint32_t *)((uint8_t *)reader + 0x08) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x0c) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x10) = 0;
    *(uint32_t *)((uint8_t *)reader + 0x14) = 0;
    *(uint16_t *)((uint8_t *)reader + 0x18) = 0;
    reader->acm_stream = 0;
    reader->output = NULL;
    reader->output_left = 0;
    reader->output_position = 0;
    reader->input_size = 0;
    reader->input = NULL;
    reader->source = 0;
    reader->looping = 1;

    vbtable = (uint32_t *)reader->vbtable;
    base_offset = vbtable[1];
    return (uint32_t)((uint8_t *)reader + base_offset);
}
