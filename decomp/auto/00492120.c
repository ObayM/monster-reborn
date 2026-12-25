#include "../types/audio_reader.h"

/* deleting destructor, called on the virtual base at 0x18 */
GAME_FN(0x492120, THISCALL, uint8_t *, PcmReader_Delete, (uint8_t *self, uint32_t flags)) {
    PcmReader *reader = (PcmReader *)(self - *(uint32_t *)(self - 4) - 0x18);
    reader->vtbl = (ADDR(PcmReader_Vtable) + 0x34);
    FIELD(uint32_t, (uint8_t *)reader + FIELD(uint32_t, reader->vbtable, 4), 4) = ADDR(PcmReader_Vtable);
    uint32_t base = FIELD(uint32_t, reader->vbtable, 4);
    FIELD(uint32_t, reader, base) = base - 0x14;
    uint32_t source = reader->source;
    if (source) VCALL(source, 8, 1);
    reader->source = 0;
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    if (flags & 1) CALL(Mem_Free, reader);
    return (uint8_t *)reader;
}
