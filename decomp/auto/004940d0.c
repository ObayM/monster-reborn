#include "../decomp.h"

/* Drops the dead tasks and runs the others, once per message pump. */
GAME_FN(0x4940d0, CDECLCALL, void, PumpTasks_RunAll, (void)) {
    uint32_t *task = GAME_VAR(uint32_t *, ADDR(PumpTasks_First));
    if (task == GAME_VAR(uint32_t *, ADDR(PumpTasks_Last))) {
        return;
    }
    /* one past the current task, so the rest can be moved down over a dead one */
    uint32_t *after = task + 1;
    do {
        uint32_t alive = CALL(PumpTasks_IsAlive, *task);
        if ((alive & 0xff) == 0) {
            uint32_t *last = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last));
            uint32_t *src = after;
            if (src != last) {
                do {
                    *(uint32_t *)((char *)task + ((char *)src - (char *)after)) = *src;
                    src++;
                } while (src != last);
            }
            GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) - 1;
        } else {
            uint32_t object = *task;
            CALL_THIS(((uint32_t *)*(uint32_t *)object)[1], object);
            task++;
            after++;
        }
    } while (task != GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)));
}
