#include "../decomp.h"

/* appends a value to a dynamic array: count at 0x4, elements start at 0x8 */
typedef struct PtrArray PtrArray;
struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* The keyboard or a game pad. */
GAME_FN(0x566330, THISCALL, void, KeyBindings_AddDevice, (PtrArray *self, uint32_t value)) {
    /* the store may land on count itself, which is then read again */
    FIELD(uint32_t, self, 8 + (uint32_t)self->count * 4) = value;
    self->count = self->count + 1;
}
