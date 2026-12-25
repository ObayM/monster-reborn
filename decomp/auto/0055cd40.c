#include "../decomp.h"

/* Appends one 20-byte element to a block-based deque using 0xff0-byte blocks. */
typedef struct Deque20 Deque20;
struct Deque20 {
    uint32_t unk00;     /* 0x00 */
    uint32_t beg_first; /* 0x04 */
    uint32_t beg_last;  /* 0x08 */
    uint32_t beg_ptr;   /* 0x0c */
    uint32_t beg_map;   /* 0x10 */
    uint32_t end_first; /* 0x14 */
    uint32_t end_last;  /* 0x18 */
    uint32_t end_ptr;   /* 0x1c */
    uint32_t end_map;   /* 0x20 */
    uint32_t map;       /* 0x24 */
    uint32_t map_cap;   /* 0x28 */
    uint32_t size;      /* 0x2c */
};
_Static_assert(offsetof(Deque20, beg_first) == 0x04 &&
               offsetof(Deque20, beg_last) == 0x08 &&
               offsetof(Deque20, beg_ptr) == 0x0c &&
               offsetof(Deque20, beg_map) == 0x10 &&
               offsetof(Deque20, end_first) == 0x14 &&
               offsetof(Deque20, end_last) == 0x18 &&
               offsetof(Deque20, end_ptr) == 0x1c &&
               offsetof(Deque20, end_map) == 0x20 &&
               offsetof(Deque20, map) == 0x24 &&
               offsetof(Deque20, map_cap) == 0x28 &&
               offsetof(Deque20, size) == 0x2c, "Deque20");

GAME_FN(0x55cd40, THISCALL, uint32_t, Deque_PushBack, (Deque20 *p, uint32_t param_2)) {
    uint32_t local[4];
    uint32_t block;
    uint32_t map;
    uint32_t slot;
    uint32_t limit;
    uint32_t idx;
    uint32_t newmap;
    uint32_t newslot;
    uint32_t v;
    uint32_t b;
    uint32_t bend;
    uint32_t old;
    uint32_t end;
    int32_t diff;

    if (p->size != 0) {
        old = p->end_ptr;
        end = p->end_last;
        if (old != end) {
            p->end_ptr = old + 0x14;
            if (p->end_ptr != end) {
                CALL(SceneEntry_Copy, old, param_2);
                v = p->size + 1;
                p->size = v;
                return v;
            }
            CALL(SceneEntry_Copy, old, param_2);
            goto alloc_after_flush;
        }
    }

alloc_plain:
    block = CALL(Mem_Alloc, 0xff0);
    if (p->size == 0) {
        p->map_cap = 2;
        map = CALL(Mem_Alloc, 8);
        p->map = map;
        *(uint32_t *)(uintptr_t)(map + 4) = block;
        CALL(Deque_InitIterator, local, block + 0x7f8, map + 4);
        p->beg_first = local[0];
        p->beg_last = local[1];
        p->beg_ptr = local[2];
        p->beg_map = local[3];
        p->end_first = local[0];
        p->end_last = local[1];
        p->end_ptr = local[2];
        p->end_map = local[3];
        goto call_write;
    }

    limit = p->map + p->map_cap * 4 - 4;
    if (p->end_map < limit) {
        slot = p->end_map + 4;
        p->end_map = slot;
        *(uint32_t *)(uintptr_t)slot = block;
        CALL(Deque_InitIterator, local, block, slot);
        p->end_first = local[0];
        p->end_last = local[1];
        p->end_ptr = local[2];
        p->end_map = local[3];
        goto call_write;
    } else {
        diff = (int32_t)(p->end_map - p->beg_map);
        idx = (uint32_t)((diff >> 2) + 1);
        newmap = CALL(Deque_GrowMap, p, idx * 2);
        newslot = newmap + idx * 4;
        *(uint32_t *)(uintptr_t)newslot = block;
        CALL(Deque_InitIterator, local, p->beg_ptr, newmap);
        p->beg_first = local[0];
        p->beg_last = local[1];
        p->beg_ptr = local[2];
        p->beg_map = local[3];
        b = *(uint32_t *)(uintptr_t)newslot;
        bend = b + 0xff0;
        p->end_first = b;
        p->end_last = bend;
        p->end_ptr = block;
        p->end_map = newslot;
        goto call_write;
    }

alloc_after_flush:
    block = CALL(Mem_Alloc, 0xff0);
    if (p->size == 0) {
        p->map_cap = 2;
        map = CALL(Mem_Alloc, 8);
        p->map = map;
        *(uint32_t *)(uintptr_t)(map + 4) = block;
        CALL(Deque_InitIterator, local, block + 0x7f8, map + 4);
        p->beg_first = local[0];
        p->beg_last = local[1];
        p->beg_ptr = local[2];
        p->beg_map = local[3];
        p->end_first = local[0];
        v = p->size + 1;
        p->end_last = local[1];
        p->size = v;
        p->end_ptr = local[2];
        p->end_map = local[3];
        return v;
    }

    limit = p->map + p->map_cap * 4 - 4;
    if (p->end_map < limit) {
        slot = p->end_map + 4;
        p->end_map = slot;
        *(uint32_t *)(uintptr_t)slot = block;
        CALL(Deque_InitIterator, local, block, slot);
        p->end_first = local[0];
        p->end_last = local[1];
        p->end_ptr = local[2];
        p->end_map = local[3];
        v = p->size + 1;
        p->size = v;
        return v;
    } else {
        diff = (int32_t)(p->end_map - p->beg_map);
        idx = (uint32_t)((diff >> 2) + 1);
        newmap = CALL(Deque_GrowMap, p, idx * 2);
        newslot = newmap + idx * 4;
        *(uint32_t *)(uintptr_t)newslot = block;
        CALL(Deque_InitIterator, local, p->beg_ptr, newmap);
        p->beg_first = local[0];
        p->beg_last = local[1];
        p->beg_ptr = local[2];
        p->beg_map = local[3];
        b = *(uint32_t *)(uintptr_t)newslot;
        bend = b + 0xff0;
        p->end_first = b;
        v = p->size + 1;
        p->end_last = bend;
        p->size = v;
        p->end_ptr = block;
        p->end_map = newslot;
        return v;
    }

call_write:
    old = p->end_ptr;
    p->end_ptr = old + 0x14;
    CALL(SceneEntry_Copy, old, param_2);
    v = p->size + 1;
    p->size = v;
    return v;
}
