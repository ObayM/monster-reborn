#include "../decomp.h"

typedef struct Obj403090 {
    uint32_t vtbl;      /* 0x00 */
    uint8_t flag;       /* 0x04 */
    uint8_t pad[0x0b];  /* 0x05 */
    uint32_t cur;       /* 0x10 */
    uint32_t next;      /* 0x14 */
} Obj403090;
_Static_assert(offsetof(Obj403090, flag) == 4 &&
               offsetof(Obj403090, cur) == 0x10 &&
               offsetof(Obj403090, next) == 0x14, "Obj403090");

/* Advances/clears the current entry if the handle dispatch succeeds. */
GAME_FN(0x403090, THISCALL, void, SoundCue_Update, (Obj403090 *self)) {
    if ((uint8_t)CALL(Audio_IsFinished, self->cur) != 0) {
        uint32_t next = self->next;
        if (next != 0) {
            self->next = 0;
            self->cur = next;
            CALL(Sound_Play, next, 0);
        } else {
            self->flag = 0;
        }
    }
}
