#include "../decomp.h"

/* Builds an AcmReader: the base subobject sits at the end, where its vbtable says. */
GAME_FN(0x4915c0, CDECLCALL, uint32_t, AcmReader_Create, (void)) {
    uint32_t reader = CALL(Mem_Alloc, 0x44);
    if (reader == 0) {
        return 0;
    }
    *(uint32_t *)(reader + 0x00) = 0x5dbf8c;
    *(uint32_t *)(reader + 0x40) = ADDR(AudioReader_BaseVtable);

    uint32_t vbtable = *(uint32_t *)(reader + 0x00);
    uint32_t offset = *(uint32_t *)(vbtable + 0x04);
    *(uint32_t *)(reader + offset) = ADDR(AcmReader_Vtable);
    vbtable = *(uint32_t *)(reader + 0x00);
    offset = *(uint32_t *)(vbtable + 0x04);
    *(uint32_t *)(reader + offset - 4) = offset - 0x40;

    *(uint32_t *)(reader + 0x04) = 0;
    *(uint32_t *)(reader + 0x08) = 0;
    *(uint32_t *)(reader + 0x0c) = 0;
    *(uint32_t *)(reader + 0x10) = 0;
    *(uint32_t *)(reader + 0x14) = 0;
    *(uint16_t *)(reader + 0x18) = 0;
    *(uint32_t *)(reader + 0x1c) = 0;
    *(uint32_t *)(reader + 0x20) = 0;
    *(uint32_t *)(reader + 0x24) = 0;
    *(uint32_t *)(reader + 0x28) = 0;
    *(uint32_t *)(reader + 0x2c) = 0;
    *(uint32_t *)(reader + 0x30) = 0;
    *(uint32_t *)(reader + 0x34) = 0;
    *(uint8_t *)(reader + 0x38) = 1;

    vbtable = *(uint32_t *)(reader + 0x00);
    offset = *(uint32_t *)(vbtable + 0x04);
    return reader + offset;
}
