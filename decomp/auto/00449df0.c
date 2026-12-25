#include "../decomp.h"

GAME_FN(0x449df0, CDECLCALL, uint32_t, Replay_GetEvent, (void)) {
    void *event = FIELD(void *, DeckStore_Instance, 0x30);
    return FIELD(uint32_t, event, 0x04);
}
