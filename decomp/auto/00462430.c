#include "../decomp.h"

/* builds a string, updates two timers, and passes a shared ref to a virtual method */
GAME_FN(0x462430, THISCALL, void, Button_Load, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    /* a2..a5 are a list node passed by value: table, object, next, prev */
    volatile uint32_t *node = STACK_ARGS(uint32_t, 1);
    uint32_t s1[4], s2[4], v[4];
    volatile uint32_t ref[4];
    uint8_t alloc;

    uint32_t r1 = CALL(String_Construct, s1, a1, &a1);
    uint32_t r2 = CALL(String_Construct, s2, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, v, r2, r1);

    {
        uint32_t edi = self + 0x10;
        uint32_t vtbl = *(volatile uint32_t *)(edi);
        uint32_t fn = *(volatile uint32_t *)(vtbl);
        CALL_THIS(fn, edi, v[0], v[1], v[2], v[3]);
    }

    CALL(String_Tidy, s2, 1);
    CALL(String_Tidy, s1, 1);

    {
        uint32_t p = *(volatile uint32_t *)(self + 0x18);
        int32_t tv = *(volatile int32_t *)(p + 4);
        *(volatile int32_t *)(self + 0xac) = tv / 1000;
        uint32_t p2 = *(volatile uint32_t *)(self + 0x18);
        int32_t tv2 = *(volatile int32_t *)(p2 + 4);
        *(volatile int32_t *)(self + 0xb4) = tv2 % 1000;
    }

    ref[0] = ADDR(SharedRef_InputVtable);
    if (node[2] != 0) {
        ref[2] = (uint32_t)node;
        ref[3] = node[3];
        *(volatile uint32_t *)(node[3] + 8) = (uint32_t)ref;
        node[3] = (uint32_t)ref;
    } else {
        ref[2] = 0;
        ref[3] = 0;
    }
    ref[1] = node[1];

    {
        uint32_t self_vtbl = *(volatile uint32_t *)(self);
        uint32_t fn = *(volatile uint32_t *)(self_vtbl + 0x20);
        CALL_THIS(fn, self, ref[0], ref[1], ref[2], ref[3]);
    }

    node[0] = ADDR(SharedRef_InputVtable);
    {
        uint32_t next = node[2];
        if (next != 0) {
            if (next == (uint32_t)node) {
                uint32_t obj = node[1];
                if (obj != 0) {
                    uint32_t obj_vtbl = *(volatile uint32_t *)(obj);
                    uint32_t fn = *(volatile uint32_t *)(obj_vtbl + 0x24);
                    CALL_THIS(fn, obj, 1);
                }
            } else {
                *(volatile uint32_t *)(next + 0xc) = node[3];
                uint32_t prev = node[3];
                *(volatile uint32_t *)(prev + 8) = node[2];
            }
        }
    }
}
