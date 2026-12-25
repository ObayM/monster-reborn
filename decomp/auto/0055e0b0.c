#include "../decomp.h"

/* move-assigns the shared reference embedded at this+0x28 from a stack-passed temporary */
GAME_FN(0x55e0b0, THISCALL, uint32_t, Sound_SetSource,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    /* arg1..arg4 are a list node passed by value: table, object, next, prev */
    volatile uint32_t *tmp = STACK_ARGS(uint32_t, 0);
    volatile uint32_t *node = (uint32_t *)((uint8_t *)self + 0x28);
    uint32_t next;
    uint32_t obj;

    if (node != tmp) {
        uint32_t vtbl = node[0];
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[1], (uint32_t *)node);

        next = tmp[2];
        if (next != 0) {
            node[2] = (uint32_t)tmp;
            uint32_t prev = tmp[3];
            node[3] = prev;
            ((uint32_t *)(uintptr_t)prev)[2] = (uint32_t)node;
            next = tmp[2];
            tmp[3] = (uint32_t)node;
        }

        obj = tmp[1];
        node[1] = obj;
    } else {
        obj = tmp[1];
        next = tmp[2];
    }

    tmp[0] = ADDR(SharedRef_AudioFactoryVtable);

    if (next != 0) {
        if (next == (uint32_t)tmp) {
            if (obj != 0) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                return CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[0], (void *)(uintptr_t)obj, 1);
            }
        } else {
            *(volatile uint32_t *)(uintptr_t)(next + 0xc) = tmp[3];
            uint32_t prev = tmp[3];
            next = tmp[2];
            *(volatile uint32_t *)(uintptr_t)(prev + 8) = next;
        }
    }

    return next;
}
