#include "../decomp.h"

/* compares the current key using the ambient key object, then subtracts 8 from the byte count and advances the key pointer by 8 */
GAME_FN(0x45ccf0, THISCALL, uint32_t, KeyRange_NotEqualAdvance_45ccf0, (uint8_t *self, uint32_t *key_ptr, uint32_t *byte_count)) {
    uint32_t res = CALL_THIS(0x45cd20, self, *key_ptr);
    *byte_count = *byte_count - 8;
    *key_ptr = *key_ptr + 8;
    return res;
}
