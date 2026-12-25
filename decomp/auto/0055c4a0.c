#include "../decomp.h"

/* constructor: initializes the object, links/unlinks the temp node built from its arguments */
GAME_FN(0x55c4a0, THISCALL, uint32_t *, SceneStack_Construct, (uint32_t *self, uint32_t a0, uint32_t a1, uint32_t *a2, uint32_t *a3)) {
    volatile uint32_t *args = STACK_ARGS(uint32_t, 0);   /* a0..a3 are a list node passed by value, others point at it */
    uint32_t *edi = self + 1;
    uint32_t *edx;
    int i;

    edi[1] = 0;
    edi[0] = ADDR(SceneFactoryRef_Vtable);
    edi[3] = 0;
    edi[2] = 0;
    self[8] = 0;
    self[7] = ADDR(SceneRef_Vtable);
    self[10] = 0;
    self[9] = 0;
    self[11] = 0xffffffff;
    *(uint8_t *)(self + 12) = (uint8_t)args[0];
    for (i = 0x0d; i <= 0x17; i++)
        self[i] = 0;
    self[0] = ADDR(SceneStack_Vtable);
    self[6] = 0xffffffff;
    self[5] = 0;

    if (edi != (uint32_t *)args) {
        CALL_THIS(*(uint32_t *)(edi[0] + 4), edi);
        if (args[2] != 0) {
            uint32_t *p = (uint32_t *)args[3];
            edi[2] = (uint32_t)args;
            edi[3] = (uint32_t)p;
            p[2] = (uint32_t)edi;
            args[3] = (uint32_t)edi;
        }
        edi[1] = args[1];
    }
    edx = (uint32_t *)args[2];

    for (i = 0; i < 0x10; i++)
        self[0x18 + i] = 0;

    args[0] = ADDR(SceneFactoryRef_Vtable);
    if (edx != 0) {
        if (edx == (uint32_t *)args) {
            CALL(Mem_Free, args[1]);
        } else {
            edx[3] = args[3];
            ((uint32_t *)args[3])[2] = args[2];
        }
    }
    return self;
}
