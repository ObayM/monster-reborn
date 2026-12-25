#include "../decomp.h"

/* multiple-inheritance destructor that releases a shared object reference */
GAME_FN(0x41c450, THISCALL, void, DetailScrollBar_Destruct, (uint8_t *self))
{
    uint8_t *base = self + 4;
    uint8_t *next;

    *(uint32_t *)self = ADDR(Control_Vtable);
    *(uint32_t *)base = ADDR(SharedRef_MouseVtable);

    next = *(uint8_t **)(base + 8);
    if (next != NULL) {
        if (next == base) {
            uint8_t *obj = *(uint8_t **)(base + 4);
            if (obj != NULL) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x24), obj, 1);
            }
        } else {
            *(uint32_t *)(next + 0xc) = *(uint32_t *)(base + 0xc);
            *(uint32_t *)(*(uint8_t **)(base + 0xc) + 8) = *(uint32_t *)(base + 8);
        }
        *(uint32_t *)(base + 0xc) = 0;
        *(uint32_t *)(base + 8) = 0;
    }

    *(uint32_t *)(base + 4) = 0;
    *(uint32_t *)base = ADDR(SharedRef_BaseVtable);
}
