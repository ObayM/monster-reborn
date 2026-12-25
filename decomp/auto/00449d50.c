#include "../decomp.h"

/* Allocates a copy of an 8-byte value, wraps it in a temporary shared-ref on the stack, and passes it to Vector_InsertReplayEvents on a member object of the game singleton at DeckStore_Instance */
typedef struct TmpRef_449d50 {
    uint32_t vtbl;              /* 0x00 */
    uint32_t *obj;              /* 0x04 */
    struct TmpRef_449d50 *next; /* 0x08 */
    struct TmpRef_449d50 *prev; /* 0x0c */
} TmpRef_449d50;
_Static_assert(offsetof(TmpRef_449d50, obj) == 4 && offsetof(TmpRef_449d50, next) == 8 && offsetof(TmpRef_449d50, prev) == 0xc, "TmpRef_449d50");

GAME_FN(0x449d50, CDECLCALL, void, Replay_AddEvent, (uint32_t *param_1)) {
    TmpRef_449d50 ref;
    uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 8);
    if (p) {
        p[0] = param_1[0];
        p[1] = param_1[1];
    }
    ref.obj = p;
    ref.prev = &ref;
    ref.vtbl = ADDR(SharedRef_ReplayEventVtable);
    ref.next = &ref;
    {
        uint32_t base = DeckStore_Instance + 4;
        CALL(Vector_InsertReplayEvents, base, FIELD(uint32_t, base, 8), 1, (uint32_t)&ref);
    }
    ref.vtbl = ADDR(SharedRef_ReplayEventVtable);
    if (ref.next) {
        if (ref.next == &ref) {
            if (ref.obj) {
                CALL(Mem_Free, ref.obj);
                return;
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }
}
