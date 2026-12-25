#include "../decomp.h"

/* a growable list of device objects: count at 0x4, entries from 0x8 */
typedef struct PtrArray PtrArray;
struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* returns the device registered at index */
GAME_FN(0x566350, THISCALL, uint32_t, KeyBindings_GetDevice, (PtrArray *self, int32_t index)) {
    return self->items[index];
}
