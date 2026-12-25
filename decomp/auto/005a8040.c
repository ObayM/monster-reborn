#include "../types/duel.h"

GAME_FN(0x5a8040, CDECLCALL, uint32_t, Card_UpkeepCost, (uint32_t kind_param))
{
    uint16_t kind = (uint16_t)kind_param;
    switch (kind) {
    case KIND_MIRROR_WALL: return 2000;
    case KIND_MESSENGER_OF_PEACE: return 100;
    case KIND_IMPERIAL_ORDER: return 700;
    case KIND_MASK_OF_BRUTALITY: return 1000;
    case KIND_FAIRY_BOX: return 500;
    default: return 0;
    }
}
