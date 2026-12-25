#include "../decomp.h"

/* constructs a DirectShow wrapper object, optionally binding to a caller-supplied interface */
GAME_FN(0x491b60, CDECLCALL, uint32_t, DShowReader_Create, (uint32_t param_1)) {
    uint32_t obj = CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }

    *(volatile uint32_t *)(obj + 0x00) = 0x5dbfc8u;
    *(volatile uint32_t *)(obj + 0x3c) = ADDR(AudioReader_BaseVtable);

    uint32_t vptr = *(volatile uint32_t *)obj;
    uint32_t off = *(volatile uint32_t *)(vptr + 4);
    *(volatile uint32_t *)(obj + off) = 0x5dbf94u;

    uint32_t vptr2 = *(volatile uint32_t *)obj;
    uint32_t off2 = *(volatile uint32_t *)(vptr2 + 4);
    *(volatile uint32_t *)(obj + off2 - 4) = off2 - 0x3cu;

    *(volatile uint32_t *)(obj + 0x1c) = 0;
    *(volatile uint32_t *)(obj + 0x20) = 0;
    *(volatile uint32_t *)(obj + 0x18) = 0;
    *(volatile uint32_t *)(obj + 0x24) = 0;
    *(volatile uint32_t *)(obj + 0x28) = 0;
    *(volatile uint32_t *)(obj + 0x2c) = 0;
    *(volatile uint32_t *)(obj + 0x30) = 0;

    uint32_t outptr = obj + 0x18u;

    if (param_1 == 0) {
        if ((uint8_t)CALL(DShowReader_CreateStream, obj) != 0) {
            goto success;
        }
        {
            /* original passes &[ebp-0x18] on the guest stack; esp after prologue is ebp-0x28 */
            uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
            *(volatile uint32_t *)slot = STR(0x5ec8f8, "InitDirectShow Failed");
            outptr = CALL(Crt_ThrowException, (uint32_t)slot, 0x5e6b98u);
        }
    }

    {
        uint32_t vtbl = *(volatile uint32_t *)param_1;
        CALL_STD(((uint32_t *)vtbl)[0], param_1, 0x5dead0u, outptr);
        *(volatile uint32_t *)(obj + 0x1c) = param_1;
        uint32_t vtbl2 = *(volatile uint32_t *)param_1;
        CALL_STD(((uint32_t *)vtbl2)[1], param_1);
        CALL(DShowReader_Open, obj + 0x3c, 0u);
    }

success:
    *(volatile uint8_t *)(obj + 0x34) = 1;
    return obj + *(volatile uint32_t *)(*(volatile uint32_t *)obj + 4);
}
