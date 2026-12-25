#include "../types/bust_up.h"

/* allocates a result screen object, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415af0, CDECLCALL, uint32_t, BustUpResult_New, (void)) {
    uint32_t self = CALL(Mem_Alloc, sizeof(BustUpResult));
    if (self == 0) {
        return 0;
    }
    CALL(BustUpResult_Construct, self);
    FIELD(uint32_t, self, 0) = ADDR(BustUpResult_Vtable);
    return self;
}
