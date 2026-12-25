#include "../decomp.h"

/* builds a DShowReader: with no interface given the reader sets DirectShow up itself, otherwise
 * the caller's interface is queried for the reader's stream, referenced and remembered */
GAME_FN(0x491b60, CDECLCALL, uint32_t, DShowReader_Create, (uint32_t unknown)) {
    uint32_t obj = CALL(Mem_Alloc, 0x40);
    if (obj == 0) {
        return 0;
    }

    *(volatile uint32_t *)(obj + 0x00) = ADDR(DShowReader_Vbtable);
    *(volatile uint32_t *)(obj + 0x3c) = ADDR(AudioReader_BaseVtable);

    /* give the AudioReader base subobject its own vbtable entry and fix its back link to the whole object */
    uint32_t vptr = *(volatile uint32_t *)obj;
    uint32_t vb_off = *(volatile uint32_t *)(vptr + 4);
    *(volatile uint32_t *)(obj + vb_off) = ADDR(DShowReader_Vtable);

    vptr = *(volatile uint32_t *)obj;
    vb_off = *(volatile uint32_t *)(vptr + 4);
    *(volatile uint32_t *)(obj + vb_off - 4) = vb_off - 0x3c;

    *(volatile uint32_t *)(obj + 0x1c) = 0;
    *(volatile uint32_t *)(obj + 0x20) = 0;
    *(volatile uint32_t *)(obj + 0x18) = 0;
    *(volatile uint32_t *)(obj + 0x24) = 0;
    *(volatile uint32_t *)(obj + 0x28) = 0;
    *(volatile uint32_t *)(obj + 0x2c) = 0;
    *(volatile uint32_t *)(obj + 0x30) = 0;

    uint32_t outptr = obj + 0x18;

    if (unknown == 0) {
        if ((uint8_t)CALL(DShowReader_CreateStream, obj) != 0) {
            goto success;
        }
        /* original passes &[ebp-0x18] on the guest stack; esp after prologue is ebp-0x28 */
        uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
        *(volatile uint32_t *)slot = STR(0x5ec8f8, "InitDirectShow Failed");
        outptr = CALL(Crt_ThrowException, (uint32_t)slot, ADDR(DShow_ThrowInfo));
    }

    uint32_t vtbl = *(volatile uint32_t *)unknown;
    CALL_STD(((uint32_t *)vtbl)[0], unknown, ADDR(Movie_IidIMediaStream), outptr);
    *(volatile uint32_t *)(obj + 0x1c) = unknown;
    vtbl = *(volatile uint32_t *)unknown;
    CALL_STD(((uint32_t *)vtbl)[1], unknown);
    CALL(DShowReader_Open, obj + 0x3c, 0);

success:
    *(volatile uint8_t *)(obj + 0x34) = 1;
    return obj + *(volatile uint32_t *)(*(volatile uint32_t *)obj + 4);
}
