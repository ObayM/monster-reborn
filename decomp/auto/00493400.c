#include "../decomp.h"

/* allocates a 0x40-byte object, installs its vtables and returns a pointer to its embedded subobject */
GAME_FN(0x493400, CDECLCALL, uint32_t, Mp3File_Create, (void)) {
    uint32_t obj = CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }
    *(uint32_t *)(obj + 0x00) = 0x5dc084;
    *(uint32_t *)(obj + 0x3c) = ADDR(WavFile_BaseVtable);
    uint32_t vt = *(uint32_t *)(obj + 0x00);
    uint32_t off = *(uint32_t *)(vt + 0x04);
    *(uint32_t *)(obj + off) = ADDR(Mp3File_Vtable);
    vt = *(uint32_t *)(obj + 0x00);
    off = *(uint32_t *)(vt + 0x04);
    *(uint32_t *)(obj + off - 0x04) = off - 0x3c;
    *(uint32_t *)(obj + 0x08) = 0;
    *(uint8_t *)(obj + 0x05) = 0;
    *(uint8_t *)(obj + 0x04) = 0;
    vt = *(uint32_t *)(obj + 0x00);
    off = *(uint32_t *)(vt + 0x04);
    return obj + off;
}
