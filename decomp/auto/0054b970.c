#include "../decomp.h"

/* sets an optional held object depending on a global mode; releases any previous object */
typedef struct Slot54b970 Slot54b970;
struct Slot54b970 {
    uint32_t f0;   /* 0x00 */
    uint8_t has;   /* 0x04 */
    uint32_t ptr;  /* 0x08 */
};
_Static_assert(offsetof(Slot54b970, has) == 4 && offsetof(Slot54b970, ptr) == 8, "Slot54b970");

/* A DirectShow movie, or the silent stand-in. */
GAME_FN(0x54b970, CDECLCALL, void, MovieRef_CreatePlayer, (Slot54b970 *slot)) {
    uint32_t state = Movie_Backend;
    uint32_t obj;
    uint32_t mem;

    if (state == 0) {
        mem = CALL(Mem_Alloc, 8);
        if (mem != 0) {
            *(uint32_t *)mem = ADDR(NoMovie_Vtable);
            *(uint8_t *)(mem + 4) = 0;
            obj = mem;
        } else {
            obj = 0;
        }
        if (slot->has == 0) {
            slot->has = 0;
            slot->ptr = 0;
        } else {
            uint32_t p = CALL(OwnedPtr_Detach, &slot->has);
            if (p != 0) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)p;
                CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)p, 1);
            }
        }
        if (obj != 0) {
            slot->ptr = obj;
            slot->has = 1;
        }
        return;
    }

    if (state != 1) return;

    mem = CALL(Mem_Alloc, 0x1d0);
    if (mem != 0) {
        obj = CALL(Movie_Construct, (void *)mem);
    } else {
        obj = 0;
    }
    if (slot->has == 0) {
        slot->has = 0;
        slot->ptr = 0;
    } else {
        uint32_t p = CALL(OwnedPtr_Detach, &slot->has);
        if (p != 0) {
            uint32_t vtbl = *(uint32_t *)(uintptr_t)p;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)p, 1);
        }
    }
    if (obj != 0) {
        slot->ptr = obj;
        slot->has = 1;
    }
    if (Movie_HasDirectShow != 0) return;

    mem = CALL(Mem_Alloc, 8);
    if (mem != 0) {
        *(uint32_t *)mem = ADDR(NoMovie_Vtable);
        *(uint8_t *)(mem + 4) = 0;
        obj = mem;
    } else {
        obj = 0;
    }

    uint8_t old = slot->has;
    slot->has = 0;
    if (old == 0) {
        slot->ptr = 0;
    } else {
        uint32_t p = slot->ptr;
        slot->ptr = 0;
        if (p != 0) {
            uint32_t vtbl = *(uint32_t *)(uintptr_t)p;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtbl, (void *)(uintptr_t)p, 1);
        }
    }
    if (obj != 0) {
        slot->ptr = obj;
        slot->has = 1;
    }
}
