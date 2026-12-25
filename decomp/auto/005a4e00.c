#include "../decomp.h"

GAME_FN(0x5a4e00, CDECLCALL, uint32_t, EndPhase_DarkNecrofear, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00u) >= 0x200u)
        return 1;

    for (;;) {
        uint32_t esi = ((g >> 8) & 0x7fu) ^ param_1;
        int32_t slot = (int32_t)CALL(Place_FindMark, esi, 0xbu, 0x5eau);

        if (slot >= 0) {
            uint32_t uVar1 = *(const uint8_t *)(Player_MarkValue
                                                + (uint32_t)slot * 2u
                                                + (esi & 1u) * 0xd44u);
            uint32_t r = CALL(Card_FindLocation, uVar1);

            if (((r >> 8) & 0xffu) == 0xeu) {
                uint32_t id = CALL(Card_FromKind, 0x5eau);
                uint32_t composed = (id & 0xffffu)
                                  | ((esi & 1u) << 31)
                                  | 0x084e0000u;
                CALL(Effect_Queue, composed, uVar1, 0u);
            }

            CALL(Player_DropMark, esi, 0x5eau, 0u);
            return 0;
        }

        uint32_t cur = GAME_VAR(uint32_t, Duel_ListState);
        uint32_t dx = ((cur & 0xff00u) + 0x100u) ^ cur;
        dx &= 0x7f00u;
        GAME_VAR(uint16_t, Duel_ListState) ^= (uint16_t)dx;

        g = GAME_VAR(uint32_t, Duel_ListState);
        if ((g & 0x7f00u) >= 0x200u)
            return 1;
    }
}
