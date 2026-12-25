#include "../decomp.h"

/* Checks a slot/card condition and submits a card entry to Summon_SpecialAsk; returns only the upper 16 bits of the final EAX */
GAME_FN(0x58f9f0, CDECLCALL, uint32_t, sub_58f9f0, (uint8_t *param_1)) {
    uint32_t eax;
    uint32_t edx;

    eax = CALL(Player_CanSpecialSummon, (uint32_t)(FIELD(uint8_t, param_1, 2) & 1));
    if (eax == 0)
        goto done;

    eax = CALL(Field_CountFreeZones, (uint32_t)(FIELD(uint8_t, param_1, 2) & 1));
    if (eax == 0)
        goto done;

    edx = (uint32_t)(FIELD(uint16_t, param_1, 4) & 0xe000);
    if (edx != 0x2000)
        goto done;

    eax = CALL(Card_FindLocation, (uint32_t)FIELD(uint16_t, param_1, 6));
    if (((eax >> 8) & 0xff) != 0xe)
        goto done;

    {
        uint32_t low = eax & 0xff;
        uint32_t slot_bit = low & 1;
        uint32_t index = (eax >> 16) + slot_bit * 849;
        uint32_t ptr = Player_Grave + index * 4u;
        uint32_t reloaded_bit = (uint32_t)(FIELD(uint8_t, param_1, 2) & 1);

        eax = CALL(Summon_SpecialAsk, reloaded_bit, ptr, 1u, 0x20u, 0xeu, low);
    }

done:
    return eax & 0xffff0000u;
}
