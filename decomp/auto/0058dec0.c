#include "../types/events.h"

/* Dark Magic Curtain's special summon, stepped by Ask_RunStep. */
GAME_FN(0x58dec0, CDECLCALL, uint16_t, Run_DarkMagicCurtain, (Effect *effect)) {
    if (!effect->negated) {
        switch (Ask_RunStep) {
        case 0x7e: {
            CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHUFFLE_DECK), 0, 0, 0);
            return 0x7d;
        }
        case 0x7f: {
            uint32_t side = effect->player;
            CALL(Summon_SpecialAsk, side, ADDR(Selection_Cards), 1, 0, 0x0d, side);
            return 0x7e;
        }
        case 0x80: {
            uint32_t side = effect->player;
            if (CALL(Player_CanSpecialSummon, side) == 0) return 0;
            side = effect->player;
            if (CALL(Field_CountFreeZones, side) == 0) return 0;
            side = effect->player;
            if (PLACE_OF(side, PLACE_ITSELF)->normal_summoned) return 0;
            uint32_t card = CALL(Card_Kind, effect->id);
            side = effect->player;
            return CALL(Selection_Build, side, card, 0) ? 0x7f : 0;
        }
        }
    }

    uint32_t side = effect->player;
    CALL(Player_ChangeFlag, side, PLAYER_FLAG_NO_NORMAL_SUMMON, 1);
    side = effect->player;
    CALL(Player_ChangeFlag, side, PLAYER_FLAG_NO_SPECIAL_SUMMON, 1);
    return 0;
}
