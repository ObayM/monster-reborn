#include "../decomp.h"

GAME_FN(0x5b2310, CDECLCALL, uint32_t, Cpu_WantsChainDestruction, (uint8_t *param_1)) {
    uint32_t i;

    if ((GAME_VAR(uint32_t, Trigger_State) & 0x7f00) == 0)
        return 0;

    for (i = 0; i < ((GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7f); i++) {
        uint8_t b = *(uint8_t *)(Trigger_Kinds + i);
        uint32_t w, side, idx, off, id;

        if (b < 5 || b > 7)
            continue;

        w = *(uint16_t *)(Trigger_Places + i * 4);
        if (((w >> 8) & 1) == (uint32_t)(param_1[2] & 1))
            continue;

        side = (w >> 8) & 1;
        idx = (w >> 9) & 0xf;
        off = side * 0xd44 + idx * 0x90;

        if ((*(uint8_t *)(Place_Flags + off) & 2) == 0)
            continue;

        if (CALL(Place_CanBeTargeted, side, idx) == 0)
            continue;

        if ((int32_t)CALL(Monster_Attack, side, idx) > 0x7d0)
            continue;

        id = CALL(Card_Kind, *(uint16_t *)(Place_Card + off) & 0xfff);
        if (CALL(Deck_CountKind, side, id) != 0)
            return 1;
    }
    return 0;
}
