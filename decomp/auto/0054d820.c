#include "../decomp.h"

/* Calls vtable[0x38](&a,&b) on obj, then dispatches on mode to call this->vtable[0x48] with adjusted coordinates. */
GAME_FN(0x54d820, THISCALL, uint32_t, sub_54d820,
        (void *self, void *obj, uint32_t a2, uint32_t a3, uint32_t mode, uint32_t a5))
{
    if (obj == (void *)0) {
        return 0xffffffffu;
    }

    /* slots the original passes to vtable[0x38]: initial contents are this and obj */
    uint32_t A = (uint32_t)self;
    uint32_t B = (uint32_t)obj;

    uint32_t vtbl_obj = FIELD(uint32_t, obj, 0);
    uint32_t fn38 = FIELD(uint32_t, (void *)vtbl_obj, 0x38);
    CALL_THIS(fn38, obj, &A, &B);

    uint32_t p2, p3;
    switch (mode) {
    case 0:
        p2 = a2 - (uint32_t)((int32_t)A >> 1);
        p3 = a3 - (uint32_t)((int32_t)B >> 1);
        break;
    case 1:
        p2 = a2;
        p3 = a3;
        break;
    case 2:
        p2 = a2 - A;
        p3 = a3;
        break;
    case 3:
        p2 = a2;
        p3 = a3 - B;
        break;
    case 4:
        p2 = a2 - A;
        p3 = a3 - B;
        break;
    default:
        return 0xfffffffeu;
    }

    uint32_t vtbl_self = FIELD(uint32_t, self, 0);
    uint32_t fn48 = FIELD(uint32_t, (void *)vtbl_self, 0x48);
    return CALL_THIS(fn48, self, obj, p2, p3, a5, 0, 0, 0);
}
