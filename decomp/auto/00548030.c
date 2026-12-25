#include "../decomp.h"

/* if enabled and attached, releases the owned object through its vtable slot 0x24 */
GAME_FN(0x548030, THISCALL, void, PadDeviceRef_Destruct, (uint8_t *self)) {
    if (self[0] != 0) {
        uint32_t *obj = (uint32_t *)*(uint32_t *)(self + 4);
        if (obj != NULL) {
            uint32_t vtbl = *obj;
            CALL_THIS(*(uint32_t *)(vtbl + 0x24), obj, 1);
        }
    }
}
