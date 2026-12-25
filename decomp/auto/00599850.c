#include "../types/duel.h"

GAME_FN(0x599850, CDECLCALL, uint32_t, CanUse_Ritual, (void *query)) {
    if (CALL(Player_CanSpecialSummon, FIELD(uint8_t, query, 2) & 1) == 0)
        return 0;
    if (CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) != 0)
        return 0;

    if ((Ritual_List & 0x1fff) == 0)
        return 0;

    uint32_t *ritual_list = &Ritual_List;
    int idx = 0;
    uint32_t entry;
    for (;;) {
        uint16_t wanted = (uint16_t)CALL(Card_Kind, FIELD(uint16_t, query, 0));
        entry = ritual_list[idx];
        if ((uint16_t)(entry >> 13 & 0x1fff) == wanted)
            break;
        if ((ritual_list[idx + 1] & 0x1fff) == 0)
            return 0;
        idx++;
    }

    if (CALL(Ritual_HasMonsterInHand, FIELD(uint8_t, query, 2) & 1, idx) == 0)
        return 0;

    if ((int32_t)CALL(Field_FindFreeZone, FIELD(uint8_t, query, 2) & 1) < 0) {
        for (int i = 0; i < 5; i++) {
            uint32_t side = FIELD(uint8_t, query, 2) & 1;
            Place *place = PLACE_OF(side, i);
            if (place->card.id != 0) {
                entry = ritual_list[idx];
                *(uint8_t *)&Ask_CostStep = 0xff;
                uint8_t run_step = Ask_RunStep;
                *(uint16_t *)&Ask_RunStep = (uint16_t)(run_step | (((entry >> 26) & 0x3f) << 8));
                if (CALL(Ritual_CanPay, query, FIELD(uint8_t, query, 2) & 1, 0, i) != 0) {
                    if (CALL(Zone_IsUsable, FIELD(uint8_t, query, 2) & 1, i) != 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    entry = ritual_list[idx];
    uint32_t card_id = CALL(Card_FromKind, entry & 0x1fff);
    uint32_t hand_levels = CALL(Ritual_HandLevels, FIELD(uint8_t, query, 2) & 1, card_id);
    uint32_t table_levels = CALL(Ritual_TableLevels, FIELD(uint8_t, query, 2) & 1);
    uint32_t needed = ritual_list[idx] >> 26;
    uint32_t sum = hand_levels + table_levels;
    return (uint32_t)((int32_t)sum >= (int32_t)needed);
}
