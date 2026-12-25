#include "../decomp.h"

/* constructor: creates a handler object (type chosen by sub_496560) and owns it */
typedef struct OwnerHolder {
    void *vtbl;      /* 0x00 */
    uint8_t owns;    /* 0x04 */
    uint32_t *obj;   /* 0x08 */
} OwnerHolder;
_Static_assert(offsetof(OwnerHolder, owns) == 4 && offsetof(OwnerHolder, obj) == 8, "OwnerHolder");

static void OwnerHolder_Make_496760(OwnerHolder *self, uint32_t vt) {
    uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 0xb0);
    uint8_t old;
    uint32_t *prev;
    if (p) {
        CALL(Canvas_Construct, p);
        *p = vt;
    }
    old = self->owns;
    self->owns = 0;
    if (old == 0) {
        self->obj = NULL;
    } else {
        prev = self->obj;
        self->obj = NULL;
        if (prev) {
            CALL_THIS(((uint32_t *)*prev)[0xe8 / 4], prev, 1);
        }
    }
    if (p) {
        self->obj = p;
        self->owns = 1;
    }
}

/* Makes the canvas class that fits the processor. */
GAME_FN(0x496760, THISCALL, OwnerHolder *, CanvasRef_Construct, (OwnerHolder *self)) {
    uint32_t t;
    self->owns = 0;
    self->obj = NULL;
    self->vtbl = (void *)ADDR(CanvasRef_Vtable);
    t = CALL(Processor_GetLevel);
    switch (t) {
    case 1:
    case 2:
        OwnerHolder_Make_496760(self, 0x5dc3c4);
        break;
    case 3:
        OwnerHolder_Make_496760(self, 0x5dc2d8);
        break;
    case 4:
        OwnerHolder_Make_496760(self, 0x5dc1ec);
        break;
    default:
        break;
    }
    return self;
}
