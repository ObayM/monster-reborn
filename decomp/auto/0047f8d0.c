#include "../decomp.h"

/* Frees the old buffer at array+4, stores a fresh one for count 32-bit elements and marks it owned (array+8 = 1).
 * When the caller passed the empty temporary that sits at this same stack slot, the new buffer is freed again instead. */
GAME_FN(0x47f8d0, THISCALL, void, AutoArray_Allocate, (uint8_t *array, int32_t count)) {
    uint8_t empty[12];
    uint32_t cards = CALL(Mem_Alloc, (uint32_t)(count * 4));
    int on_stack = array == empty;
    if (!on_stack) {
        if (FIELD(uint32_t, array, 4) != 0 && FIELD(uint8_t, array, 8) != 0) {
            CALL(Mem_Free, FIELD(uint32_t, array, 4));
            FIELD(uint8_t, array, 8) = 0;
        }
        FIELD(uint32_t, array, 4) = cards;
        FIELD(uint8_t, array, 8) = 1;
    }
    if (cards != 0 && on_stack) {
        CALL(Mem_Free, cards);
    }
}
