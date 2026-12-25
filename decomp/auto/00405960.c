#include "../cards.h"

/* unpacks the packed summon arguments, then carries out Command_NormalSummon */
GAME_FN(0x405960, CDECLCALL, uint32_t, Command_NormalSummonPacked, (void)) {
    if ((STATE & 0x7f) == 0) {
        uint16_t packed = ARG(2);
        ARG(2) = (uint16_t)((packed & 0x0f) << 8 | (packed & 0xf0) >> 4);
        ARG(3) = (uint16_t)((packed >> 8 & 1) | (packed >> 9 & 1) << 8);
    }
    return CALL(Command_NormalSummon);
}
