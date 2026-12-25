#include "../decomp.h"

/* the list of input devices at the front of a KeyBindings object: count at 0x4, entries from 0x8 */
typedef struct PtrArray PtrArray;
struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* forgets which devices are registered */
GAME_FN(0x566320, THISCALL, void, KeyBindings_ClearDevices, (PtrArray *self)) {
    self->count = 0;
}
