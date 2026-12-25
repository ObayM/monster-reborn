#include "../decomp.h"

/* Writes or merges a record into a buffer selected by param3/param2 using the descriptor in param4. */
GAME_FN(0x5c6aad, CDECLCALL, void, sub_5c6aad, (uint8_t *param1, uint32_t param2, uint8_t *param3, uint8_t *param4)) {
    uint32_t obj;
    uint32_t base;
    uint32_t *target;

    obj = FIELD(uint32_t, param3, 4);
    if (obj == 0) return;
    if (*(uint8_t *)(obj + 8) == 0) return;

    base = FIELD(uint32_t, param3, 8);
    if (base == 0) return;

    target = (uint32_t *)(base + param2 + 0xc);

    if ((*(uint8_t *)param3 & 8) != 0) {
        if (CALL(Memory_IsReadable, FIELD(uint32_t, param1, 0x18), 1) != 0 &&
            CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t x = FIELD(uint32_t, param1, 0x18);
            *target = x;
            *target = CALL(sub_5c6cd8, x, param4 + 8);
            return;
        }
        CALL(inconsistency_5c6f1b);
        return;
    }

    if ((*(uint8_t *)param4 & 1) != 0) {
        if (CALL(Memory_IsReadable, FIELD(uint32_t, param1, 0x18), 1) != 0 &&
            CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t count = FIELD(uint32_t, param4, 0x14);
            uint32_t x = FIELD(uint32_t, param1, 0x18);
            CALL(memmove_5c38c0, target, x, count);
            if (FIELD(uint32_t, param4, 0x14) != 4) return;
            uint32_t v = *target;
            if (v == 0) return;
            *target = CALL(sub_5c6cd8, v, param4 + 8);
            return;
        }
        CALL(inconsistency_5c6f1b);
        return;
    }

    if (FIELD(uint32_t, param4, 0x18) == 0) {
        if (CALL(Memory_IsReadable, FIELD(uint32_t, param1, 0x18), 1) != 0 &&
            CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t count = FIELD(uint32_t, param4, 0x14);
            uint32_t x = FIELD(uint32_t, param1, 0x18);
            uint32_t v = CALL(sub_5c6cd8, x, param4 + 8);
            CALL(memmove_5c38c0, target, v, count);
            return;
        }
        CALL(inconsistency_5c6f1b);
        return;
    }

    if (CALL(Memory_IsReadable, FIELD(uint32_t, param1, 0x18), 1) != 0 &&
        CALL(Mem_IsWritable, target, 1) != 0 &&
        CALL(IsValidCodePointer_5ccde4, FIELD(uint32_t, param4, 0x18)) != 0) {
        if ((*(uint8_t *)param4 & 4) != 0) {
            uint32_t x = FIELD(uint32_t, param1, 0x18);
            uint32_t v = CALL(sub_5c6cd8, x, param4 + 8);
            CALL_CDECL(0x5c3275, target, FIELD(uint32_t, param4, 0x18), v, 1);
        } else {
            uint32_t x = FIELD(uint32_t, param1, 0x18);
            uint32_t v = CALL(sub_5c6cd8, x, param4 + 8);
            CALL_CDECL(0x5c326e, target, FIELD(uint32_t, param4, 0x18), v);
        }
        return;
    }
    CALL(inconsistency_5c6f1b);
}
