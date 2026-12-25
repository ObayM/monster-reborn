#include "../pictures.h"

/* swaps in a new picture: tells the old one the slot is going away, then clears the table entry and
 * returns the color of the new picture's entry */
GAME_FN(0x480130, THISCALL, uint32_t, Pointer_GetPicture, (uint32_t self, uint32_t arg)) {
    volatile uint32_t *slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = arg;

    uint32_t obj = FIELD(uint32_t, self, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, (uint32_t)(uintptr_t)slot);

    uint32_t picture = *slot;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 8), self, picture, 0xffffffff);

    uint32_t table = FIELD(uint32_t, self, 0x28);
    uint32_t index = *slot;
    FIELD(uint32_t, table, index * 4) = 0;

    uint32_t base = FIELD(uint32_t, self, 0x60);
    uint32_t color_index = *slot;
    return FIELD(uint32_t, base, color_index * 8 + 4);
}
