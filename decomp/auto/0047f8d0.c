#include "../decomp.h"

/* Shape of the caller's auto array: the element buffer at +4 and a flag saying this object owns it at +8. */
typedef struct AutoArray {
    uint32_t head;       /* 0x00 not touched here */
    uint32_t buffer;     /* 0x04 the element memory */
    uint8_t owned;       /* 0x08 set while buffer came from Mem_Alloc */
} AutoArray;

/* Frees the old buffer, stores a fresh one for count 32-bit elements and marks it owned.
 * When the caller passed the empty temporary that sits at this same stack slot, the new buffer is freed again instead. */
GAME_FN(0x47f8d0, THISCALL, void, AutoArray_Allocate, (AutoArray *array, int32_t count)) {
    uint8_t empty[12];
    uint32_t buffer = CALL(Mem_Alloc, count * 4);
    int on_stack = (uint8_t *)array == empty;
    if (!on_stack) {
        if (array->buffer != 0 && array->owned != 0) {
            CALL(Mem_Free, array->buffer);
            array->owned = 0;
        }
        array->buffer = buffer;
        array->owned = 1;
    }
    if (buffer != 0 && on_stack) {
        CALL(Mem_Free, buffer);
    }
}
