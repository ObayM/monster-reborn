#include "../types/audio_reader.h"

/* allocates a PcmReader, fills in its vtable pointers (virtual-base style layout) and returns the base subobject */
GAME_FN(0x492080, CDECLCALL, uint32_t, PcmReader_Create, (void)) {
    PcmReader *reader = (PcmReader *)CALL(Mem_Alloc, sizeof(PcmReader), 0);
    if (reader == NULL) {
        return 0;
    }
    reader->vbtable = 0x5dc008;
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    reader->source = 0;
    reader->looping = 1;
    reader->vtbl = ADDR(PcmReader_Vtable) + 0x34;
    uint32_t base_offset = *(uint32_t *)(reader->vbtable + 4);
    *(uint32_t *)((uint8_t *)reader + base_offset + 4) = ADDR(PcmReader_Vtable);
    base_offset = *(uint32_t *)(reader->vbtable + 4);
    *(uint32_t *)((uint8_t *)reader + base_offset) = base_offset - 0x14;
    return (uint32_t)((uint8_t *)reader + 4 + *(uint32_t *)(reader->vbtable + 4));
}
