#include "../decomp.h"

GAME_FN(0x5bc580, CDECLCALL, void, Event_ReadReplay, (uint32_t param_1)) {
    uint32_t iVar1 = CALL(Replay_AtEnd);
    uint8_t *puVar2;
    uint16_t w0, w1, w2, w3;

    if (iVar1 != 0) {
        GAME_VAR(uint8_t, 0xa54e5d) |= 2;
        return;
    }
    for (;;) {
        puVar2 = (uint8_t *)CALL(Replay_GetEvent);
        w0 = *(uint16_t *)(puVar2 + 0x0);
        w1 = *(uint16_t *)(puVar2 + 0x2);
        w2 = *(uint16_t *)(puVar2 + 0x4);
        w3 = *(uint16_t *)(puVar2 + 0x6);
        CALL(Event_Append, (uint32_t)w0, (uint32_t)w1, (uint32_t)w2, (uint32_t)w3);
        CALL(Replay_Advance);
        if (param_1 == 0) {
            return;
        }
        iVar1 = CALL(Replay_AtEnd);
        if (iVar1 != 0) {
            break;
        }
    }
    GAME_VAR(uint8_t, 0xa54e5d) |= 2;
}
