#include "../decomp.h"

/* constructs an empty map: copies the two one-byte compare/allocator objects and creates the shared nil header once */
GAME_FN(0x495720, THISCALL, uint32_t, ComMap_Construct, (uint8_t *self, uint8_t *alloc, uint8_t *compare)) {
    uint32_t dummy[2];
    FIELD(uint8_t, self, 0) = *compare;
    FIELD(uint8_t, self, 1) = *alloc;
    FIELD(uint8_t, self, 8) = 0;
    CALL(CritSec_Enter, &dummy[0]);

    if (ComMap_Nil == 0) {
        uint32_t *nil = (uint32_t *)CALL(Mem_Alloc, 0x18);
        FIELD(uint32_t, nil, 4) = 0;
        FIELD(uint32_t, nil, 0x14) = 1;
        ComMap_Nil = (uint32_t)nil;
        FIELD(uint32_t, nil, 0) = 0;
        *(uint32_t *)(ComMap_Nil + 8) = 0;
    }
    ComMap_NilUsers = ComMap_NilUsers + 1;

    uint32_t nil = ComMap_Nil;
    uint32_t *header = (uint32_t *)CALL(Mem_Alloc, 0x18);
    FIELD(uint32_t, header, 4) = nil;
    FIELD(uint32_t, header, 0x14) = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)header;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, header, 0) = (uint32_t)header;

    header = (uint32_t *)FIELD(uint32_t, self, 4);
    FIELD(uint32_t, header, 8) = (uint32_t)header;
    CALL_THIS(AT_CritSec_Leave, &dummy[0]);
    return (uint32_t)self;
}
