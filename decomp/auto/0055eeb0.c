#include "../decomp.h"

/* iterate the global list and call virtual method 0x48 on each node's object */
GAME_FN(0x55eeb0, CDECLCALL, uint32_t, Sound_StopAll, (void)) {
    uint32_t *it;
    if (Sound_SetCount != 0) {
        uint32_t *head = GAME_VAR(uint32_t *, ADDR(Sound_SetHead));
        it = (uint32_t *)head[0];
        if ((uint32_t *)it != head) {
            do {
                uint32_t *obj = (uint32_t *)it[3];
                CALL_THIS(((uint32_t *)obj[0])[0x48 / 4], obj);
                CALL(SoundSetIterator_Increment, &it);
            } while (it != GAME_VAR(uint32_t *, ADDR(Sound_SetHead)));
        }
    }
    return 0;
}
