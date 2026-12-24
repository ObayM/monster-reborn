#include "../decomp.h"

/* Checks whether the object's component is enabled and, if so, triggers its shutdown and waits for a state transition. */
GAME_FN(0x490b80, THISCALL, uint32_t, sub_490b80, (void *thisPtr, uint32_t unusedArg)) {
    uint32_t base = (uint32_t)thisPtr - *(uint32_t *)((uint8_t *)thisPtr - 4);

    if (*(uint8_t *)(base - 0x56) == 0) {
        return 0;
    }

    uint32_t obj = base - 0x6c;
    uint32_t vtable = *(uint32_t *)obj;

    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), obj) != 0) {
        vtable = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vtable + 8), obj);

        vtable = *(uint32_t *)obj;
        uint32_t result = CALL_THIS(*(uint32_t *)(vtable + 0x1c), obj, 100);

        while (result == 0) {
            vtable = *(uint32_t *)obj;
            result = CALL_THIS(*(uint32_t *)(vtable + 0x1c), obj, 100);
        }
    }

    return 1;
}
