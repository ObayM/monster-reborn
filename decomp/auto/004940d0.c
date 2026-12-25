#include "../decomp.h"

/* Drops the dead tasks and runs the others, once per message pump. */
GAME_FN(0x4940d0, CDECLCALL, void, PumpTasks_RunAll, (void)) {
    uint32_t *esi = GAME_VAR(uint32_t *, ADDR(PumpTasks_First));
    if (esi == GAME_VAR(uint32_t *, ADDR(PumpTasks_Last))) {
        return;
    }
    uint32_t *edi = esi + 1;
    do {
        uint32_t r = CALL(PumpTasks_IsAlive, *esi);
        if ((r & 0xff) == 0) {
            uint32_t *end = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last));
            uint32_t *p = edi;
            if (p != end) {
                do {
                    *(uint32_t *)((char *)esi + ((char *)p - (char *)edi)) = *p;
                    p++;
                } while (p != end);
            }
            GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) = GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)) - 1;
        } else {
            uint32_t obj = *esi;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[1], obj);
            esi++;
            edi++;
        }
    } while (esi != GAME_VAR(uint32_t *, ADDR(PumpTasks_Last)));
}
