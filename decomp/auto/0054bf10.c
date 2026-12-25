#include "../decomp.h"

/* tears down the object's members and resets its vtables */
GAME_FN(0x54bf10, THISCALL, uint32_t, Movie_Destruct, (uint8_t *self)) {
    uint8_t *ptr;
    uint8_t count;
    uint32_t result;

    *(uint32_t *)self = ADDR(Movie_Vtable);
    *(uint32_t *)(self + 4) = ADDR(Movie_HookVtable);
    CALL(Movie_Close, (void *)self);

    if (*(uint8_t *)(self + 0x1c4) != 0) {
        uint8_t *obj = *(uint8_t **)(self + 0x1c8);
        if (obj != NULL) {
            uint8_t *vtable = *(uint8_t **)obj;
            CALL_THIS(*(uint32_t *)vtable, (void *)obj, 1);
        }
    }

    ptr = *(uint8_t **)(self + 0x164);
    if (ptr != NULL) {
        count = *(uint8_t *)(ptr - 1);
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (void *)(ptr - 2));
        } else {
            *(uint8_t *)(ptr - 1) = (uint8_t)(count - 1);
        }
    }

    *(uint32_t *)(self + 0x164) = 0;
    *(uint32_t *)(self + 0x168) = 0;
    *(uint32_t *)(self + 0x16c) = 0;

    CALL(GameFile_Destruct, (void *)(self + 0x130));
    CALL(CanvasRef_Destruct, (void *)(self + 0x114));
    CALL(Surface_Destruct, (void *)(self + 0x94));
    CALL(Surface_Destruct, (void *)(self + 0x14));

    result = CALL(UnderHook_Destruct, self ? (void *)(self + 4) : NULL);

    *(uint32_t *)self = ADDR(MovieBase_Vtable);
    return result;
}
