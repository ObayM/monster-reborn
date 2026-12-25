#include "../cards.h"

/* cards that gain their user a thousand life points, one of them both players */
GAME_FN(0x584de0, CDECLCALL, uint16_t, Run_GainThousand, (Effect *effect))
{
    if (effect->negated)
        return 0;

    switch (KIND(effect->id)) {
    case 0x523:
        CALL(Player_GainLife, effect->player, 1000);
        CALL(Player_GainLife, 1 - effect->player, 1000);
        break;
    case 0x5a2:
        CALL(Player_GainLife, effect->player, 1000);
    }
    return 0;
}
