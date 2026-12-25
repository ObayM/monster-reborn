#include "../types/duel.h"

/* Cyber Stein: special summons a monster from the fusion deck */
GAME_FN(0x585420, CDECLCALL, uint16_t, Run_CyberStein, (Effect *effect))
{
    if (effect->negated)
        return 0;

    uint32_t step = Ask_RunStep;
    uint32_t player = effect->player;

    switch (step) {
    case 0x7e: {
        uint32_t entry = CALL(Table_GetEntry, 1, 0, 0, PLACE_FUSION, player);
        CALL(Summon_Special, player, entry, 1, 0, 0, PLACE_FUSION, player);
        return 0;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, effect->id, 0);
        kind &= 0xffff;
        CALL(Selection_Open, player, 6, kind, 0);
        return 0x7e;
    }
    case 0x80:
        if (PLAYER_OF(player)->fusion_count == 0)
            return 0;
        if (CALL(Field_CountFreeZones, player) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, player) == 0)
            return 0;
        if (IS_COMPUTER(player)) {
            CALL(Cpu_PickCard, player, effect->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1a);
        return 0x7f;
    }
    return 0;
}
