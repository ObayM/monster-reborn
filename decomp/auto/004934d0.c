#include "../types/audio_reader.h"

/* The delete of an Mp3File: walks back through the virtual-base table to the whole object,
 * restores the vtable pointers, runs the destructor and frees the memory when asked */
GAME_FN(0x4934d0, THISCALL, uint32_t, Mp3File_Delete, (uint32_t self, uint32_t flags)) {
    uint8_t *base = (uint8_t *)(uintptr_t)(self - *(uint32_t *)(self - 4) - 0x3c);

    uint32_t offset = *(uint32_t *)(*(uint32_t *)base + 4);
    *(uint32_t *)(base + offset) = ADDR(Mp3File_Vtable);

    offset = *(uint32_t *)(*(uint32_t *)base + 4);
    *(uint32_t *)(base + offset - 4) = offset - 0x3c;

    offset = *(uint32_t *)(*(uint32_t *)base + 4);
    uint8_t *reader = base + offset;
    VCALL(reader, READER_DELETE);

    *(uint32_t *)(base + 0x3c) = ADDR(WavFile_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, base);
    }
    return (uint32_t)base;
}
