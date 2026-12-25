#include "../types/pad.h"

/* if enabled and attached, releases the owned object through its vtable slot 0x24 */
GAME_FN(0x548030, THISCALL, void, PadDeviceRef_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        void *obj = *(void **)(self + 4);
        if (obj != NULL) {
            VCALL(obj, PAD_DEVICE_DELETE, 1);
        }
    }
}
