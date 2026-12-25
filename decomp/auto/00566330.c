#include "../decomp.h"

/* a growable list of device objects: count at 0x4, entries from 0x8 */
typedef struct PtrArray PtrArray;
struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* registers one more input device */
GAME_FN(0x566330, THISCALL, void, KeyBindings_AddDevice, (PtrArray *self, uint32_t device)) {
    /* the store may land on count itself, which is then read again */
    self->items[self->count] = device;
    self->count = self->count + 1;
}
