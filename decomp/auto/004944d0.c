#include "../decomp.h"

typedef struct Slot494 {
    uint8_t flag;   /* 0x00 */
    uint8_t pad[3];
    uint32_t ptr;   /* 0x04 */
} Slot494;
_Static_assert(offsetof(Slot494, ptr) == 4 && sizeof(Slot494) == 8, "Slot494");

/* Removes the entries owned by the given key from a locked global array, shifting later entries down and releasing the vacated tail */
GAME_FN(0x4944d0, CDECLCALL, uint32_t, sub_4944d0, (uint32_t key)) {
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    CALL(CriticalSection_Enter, 0x5f34a8);
    Slot494 *b = GAME_VAR(Slot494 *, 0x5f34cc);
    Slot494 *e = GAME_VAR(Slot494 *, 0x5f34d0);
    if (b != e) {
        do {
            uint32_t obj = b->ptr;
            if (FIELD(uint32_t, obj, 0) == key) {
                if (FIELD(uint32_t, obj, 0x10) == tid) {
                    FIELD(uint32_t, obj, 0x10) = 0;
                }
                e = GAME_VAR(Slot494 *, 0x5f34d0);
                for (Slot494 *d = b + 1; d != e; d++) {
                    Slot494 *s = d - 1;
                    if (s->ptr == d->ptr) {
                        s->flag = d->flag;
                        d->flag = 0;
                    } else {
                        if (s->flag != 0) {
                            CALL(sub_54a2d0, s->ptr);
                        }
                        s->flag = d->flag;
                        d->flag = 0;
                        s->ptr = d->ptr;
                    }
                }
                e = GAME_VAR(Slot494 *, 0x5f34d0);
                for (Slot494 *s = e - 1; s != e; s++) {
                    if (s->flag != 0) {
                        CALL(sub_54a2d0, s->ptr);
                    }
                }
                e = GAME_VAR(Slot494 *, 0x5f34d0);
                e = e - 1;
                GAME_VAR(Slot494 *, 0x5f34d0) = e;
            } else {
                b++;
            }
        } while (b != e);
    }
    return CALL(CriticalSection_Leave, 0x5f34a8);
}
