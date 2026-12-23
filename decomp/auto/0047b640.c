#include "../decomp.h"

/* initializes an object with a vtable and an allocated 0x44c-byte member object */
GAME_FN(0x47b640, STDCALL, uint32_t, Ctor_47b640, (uint32_t *param_1)) {
    uint32_t obj = (uint32_t)CALL_CDECL(0x54a1d0, 0x44c);
    if (obj != 0) {
        CALL_THIS(0x4591d0, (void *)obj);
        CALL_THIS(0x4a9cc0, (void *)(obj + 0x3cc));
        FIELD(uint32_t, (void *)obj, 0x0) = 0x5db9dc;
    } else {
        obj = 0;
    }
    FIELD(uint32_t, param_1, 0x4) = obj;
    FIELD(uint32_t, param_1, 0x0) = 0x5da9f0;
    FIELD(uint32_t, param_1, 0xc) = (uint32_t)param_1;
    FIELD(uint32_t, param_1, 0x8) = (uint32_t)param_1;
    return (uint32_t)param_1;
}
