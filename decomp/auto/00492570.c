#include "../types/audio_reader.h"

/* allocates a WavFile, constructs it and returns the pointer callers use as this */
GAME_FN(0x492570, CDECLCALL, uint32_t, WavFile_Create, (void)) {
    WavFile *file = (WavFile *)CALL(Mem_Alloc, sizeof(WavFile));
    if (file == NULL) {
        return 0;
    }
    file->vbtable = ADDR(WavFile_Vbtable);
    file->base_vtbl = ADDR(WavFile_BaseVtable);
    file->name.alloc = 0;
    String_Reset(&file->name);
    file->format = NULL;
    CALL(GameFile_Construct, file->file);
    uint32_t off = FIELD(uint32_t, file->vbtable, 4);
    FIELD(uint32_t, file, off) = ADDR(WavFile_Vtable);
    off = FIELD(uint32_t, file->vbtable, 4);
    FIELD(uint32_t, file, off - 4) = off - 0x54;
    off = FIELD(uint32_t, file->vbtable, 4);
    return (uint32_t)((uint8_t *)file + off);
}
