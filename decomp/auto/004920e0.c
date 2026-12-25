#include "../types/audio_reader.h"

/* tail-jumps to vtable slot 0x20 of the WavFile in reader->source */
GAME_FN(0x4920e0, THISCALL, uint32_t, PcmReader_GetDataSize, (PcmReader *reader)) {
    void *source = (void *)(uintptr_t)reader->source;
    uint32_t vtbl = FIELD(uint32_t, source, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x20);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, source);
}
