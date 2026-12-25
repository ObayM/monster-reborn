#include "../types/keys.h"

/* a growable list of device objects: count at 0x4, entries from 0x8 */
typedef struct PtrArray PtrArray;
struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* Reads all devices and listens to them again. */
GAME_FN(0x566360, THISCALL, void, KeyBindings_Update, (GameKeys *self)) {
    self->disabled = 0;
    PtrArray *devices = (PtrArray *)self;
    for (int32_t i = 0; i < devices->count; i++) {
        void *device = (void *)devices->items[i];
        VCALL(device, 0x04);
    }
}
