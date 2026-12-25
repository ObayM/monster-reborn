#include "../cards.h"

/* unpacks the packed spell arguments, then carries out Command_PlaySpell */
GAME_FN(0x405c60, CDECLCALL, uint32_t, Command_PlaySpellPacked, (void)) {
    if ((STATE & 0x7f) == 0) {
        uint16_t packed = ARG(2);
        uint16_t extra = ARG(3) & 0xff;
        ARG(2) = (uint16_t)((packed & 0x0f) << 8 | (packed & 0xf0) >> 4);
        ARG(3) = (uint16_t)((packed >> 8 & 1) | extra << 8);
    }
    return CALL(Command_PlaySpell);
}
