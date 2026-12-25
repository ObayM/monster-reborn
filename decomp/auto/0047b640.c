#include "../decomp.h"

/* initializes an object with a vtable and an allocated 0x44c-byte member object */
GAME_FN(0x47b640, STDCALL, uint32_t, TextLayoutFactory_CreateBox, (uint32_t *param_1)) {
    uint32_t obj = (uint32_t)CALL(Mem_Alloc, 0x44c);
    if (obj != 0) {
        CALL(TextLayout_Construct, (void *)obj);
        CALL(Surface_Construct, (void *)(obj + 0x3cc));
        FIELD(uint32_t, (void *)obj, 0x0) = ADDR(TextBox_Vtable);
    } else {
        obj = 0;
    }
    FIELD(uint32_t, param_1, 0x4) = obj;
    FIELD(uint32_t, param_1, 0x0) = ADDR(SharedRef_TextLayoutVtable);
    FIELD(uint32_t, param_1, 0xc) = (uint32_t)param_1;
    FIELD(uint32_t, param_1, 0x8) = (uint32_t)param_1;
    return (uint32_t)param_1;
}
