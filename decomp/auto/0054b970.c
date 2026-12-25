#include "../decomp.h"

/* sets an optional held object depending on a global mode; releases any previous object */
typedef struct Slot54b970 Slot54b970;
struct Slot54b970 {
    uint32_t f0;     /* 0x00 */
    uint8_t owns;    /* 0x04 */
    uint32_t player; /* 0x08 */
};
_Static_assert(offsetof(Slot54b970, owns) == 4 && offsetof(Slot54b970, player) == 8, "Slot54b970");

/* A DirectShow movie, or the silent stand-in. */
GAME_FN(0x54b970, CDECLCALL, void, MovieRef_CreatePlayer, (Slot54b970 *slot)) {
    uint32_t backend = Movie_Backend;
    uint32_t player;
    uint32_t mem;

    if (backend == 0) {
        mem = CALL(Mem_Alloc, 8);
        if (mem != 0) {
            *(uint32_t *)mem = ADDR(NoMovie_Vtable);
            *(uint8_t *)(mem + 4) = 0;
            player = mem;
        } else {
            player = 0;
        }
        if (slot->owns == 0) {
            slot->owns = 0;
            slot->player = 0;
        } else {
            uint32_t old = CALL(OwnedPtr_Detach, &slot->owns);
            if (old != 0) {
                uint32_t vtable = *(uint32_t *)(uintptr_t)old;
                CALL_THIS(*(uint32_t *)(uintptr_t)vtable, (void *)(uintptr_t)old, 1);
            }
        }
        if (player != 0) {
            slot->player = player;
            slot->owns = 1;
        }
        return;
    }

    if (backend != 1) return;

    mem = CALL(Mem_Alloc, 0x1d0);
    if (mem != 0) {
        player = CALL(Movie_Construct, (void *)mem);
    } else {
        player = 0;
    }
    if (slot->owns == 0) {
        slot->owns = 0;
        slot->player = 0;
    } else {
        uint32_t old = CALL(OwnedPtr_Detach, &slot->owns);
        if (old != 0) {
            uint32_t vtable = *(uint32_t *)(uintptr_t)old;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtable, (void *)(uintptr_t)old, 1);
        }
    }
    if (player != 0) {
        slot->player = player;
        slot->owns = 1;
    }
    if (Movie_HasDirectShow != 0) return;

    mem = CALL(Mem_Alloc, 8);
    if (mem != 0) {
        *(uint32_t *)mem = ADDR(NoMovie_Vtable);
        *(uint8_t *)(mem + 4) = 0;
        player = mem;
    } else {
        player = 0;
    }

    uint8_t had = slot->owns;
    slot->owns = 0;
    if (had == 0) {
        slot->player = 0;
    } else {
        uint32_t old_player = slot->player;
        slot->player = 0;
        if (old_player != 0) {
            uint32_t vtable = *(uint32_t *)(uintptr_t)old_player;
            CALL_THIS(*(uint32_t *)(uintptr_t)vtable, (void *)(uintptr_t)old_player, 1);
        }
    }
    if (player != 0) {
        slot->player = player;
        slot->owns = 1;
    }
}
