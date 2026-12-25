#include "../decomp.h"

/* forwards six arguments to the virtual method at offset 0x38 of the object referenced at this+8 */
GAME_FN(0x45afc0, THISCALL, uint32_t, Holder_CallSlot38,
        (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    uint32_t *obj = *(uint32_t **)(self + 8);
    uint32_t *vtbl = (uint32_t *)obj[0];
    return CALL_THIS(vtbl[0x38 / 4], obj, a1, a2, a3, a4, a5, a6);
}
