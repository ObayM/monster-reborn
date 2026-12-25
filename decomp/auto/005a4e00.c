#include "../decomp.h"

/* Searches candidate side ids for a field slot, then performs the associated card notification. */
GAME_FN(0x5a4e00, CDECLCALL, uint32_t, sub_5a4e00, (uint32_t param_1)) {
    uint32_t g = GAME_VAR(uint32_t, 0xa57800);
    if ((g & 0x7f00u) >= 0x200u)
        return 1;

    for (;;) {
        uint32_t esi = ((g >> 8) & 0x7fu) ^ param_1;
        int32_t slot = (int32_t)CALL(Field_FindSlotByCardId, esi, 0xbu, 0x5eau);

        if (slot >= 0) {
            uint32_t uVar1 = *(const uint8_t *)(0xa563f1u
                                                + (uint32_t)slot * 2u
                                                + (esi & 1u) * 0xd44u);
            uint32_t r = CALL(Card_FindLocation, uVar1);

            if (((r >> 8) & 0xffu) == 0xeu) {
                uint32_t id = CALL(Card_GetIntID, 0x5eau);
                uint32_t composed = (id & 0xffffu)
                                  | ((esi & 1u) << 31)
                                  | 0x084e0000u;
                CALL(sub_5ba490, composed, uVar1, 0u);
            }

            CALL(sub_5797c0, esi, 0x5eau, 0u);
            return 0;
        }

        uint32_t cur = GAME_VAR(uint32_t, 0xa57800);
        uint32_t dx = ((cur & 0xff00u) + 0x100u) ^ cur;
        dx &= 0x7f00u;
        GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)dx;

        g = GAME_VAR(uint32_t, 0xa57800);
        if ((g & 0x7f00u) >= 0x200u)
            return 1;
    }
}
