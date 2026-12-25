#include "../types/screen_object.h"

/* Returns the difference of the values at offset 0x0c in the two objects' vtables. */
GAME_FN(0x45d150, CDECLCALL, int32_t, ScreenObject_CompareLayer, (ScreenObject *object_a, ScreenObject *object_b)) {
    uint32_t *vtbl_a = (uint32_t *)object_a->vtbl;
    uint32_t *vtbl_b = (uint32_t *)object_b->vtbl;
    return (int32_t)(vtbl_a[3] - vtbl_b[3]);
}
