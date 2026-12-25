#include "../decomp.h"

/* prepares one new vector element: marks the allocator byte and zeroes the three pointers */
GAME_FN(0x4597b0, THISCALL, void, Vector_ConstructElement, (uint8_t *element)) {
    *element = (uint8_t)((uint32_t)element >> 24);
    FIELD(uint32_t, element, 0x04) = 0;
    FIELD(uint32_t, element, 0x08) = 0;
    FIELD(uint32_t, element, 0x0c) = 0;
}
