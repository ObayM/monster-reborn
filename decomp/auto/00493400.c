#include "../decomp.h"

/* allocates a 0x40-byte object, installs its vtables and returns a pointer to its embedded subobject */
GAME_FN(0x493400, CDECLCALL, uint32_t, Mp3File_Create, (void)) {
    uint32_t obj = CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }
    *(uint32_t *)(obj + 0x00) = ADDR(Mp3File_Vbtable);
    *(uint32_t *)(obj + 0x3c) = ADDR(WavFile_BaseVtable);
    uint32_t vbtable = *(uint32_t *)(obj + 0x00);
    uint32_t sub_offset = *(uint32_t *)(vbtable + 0x04);
    *(uint32_t *)(obj + sub_offset) = ADDR(Mp3File_Vtable);
    vbtable = *(uint32_t *)(obj + 0x00);
    sub_offset = *(uint32_t *)(vbtable + 0x04);
    *(uint32_t *)(obj + sub_offset - 0x04) = sub_offset - 0x3c;
    *(uint32_t *)(obj + 0x08) = 0;
    *(uint8_t *)(obj + 0x05) = 0;
    *(uint8_t *)(obj + 0x04) = 0;
    vbtable = *(uint32_t *)(obj + 0x00);
    sub_offset = *(uint32_t *)(vbtable + 0x04);
    return obj + sub_offset;
}
