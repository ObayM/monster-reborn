#include "../types/events.h"

/* puts an event on the list as it is, without working out card kinds */
GAME_FN(0x5b9370, CDECLCALL, void, Event_Append, (uint32_t word, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t count = EVENTS.count;
    if (count < 0x100) {
        uint16_t *slot = (uint16_t *)&EVENTS.waiting[count];
        slot[0] = (uint16_t)word;
        slot[1] = (uint16_t)arg1;
        slot[2] = (uint16_t)arg2;
        slot[3] = (uint16_t)arg3;
        EVENTS.count = count + 1;
    }
}
