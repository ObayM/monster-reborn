#include "../decomp.h"

/* whether the player can pay the tributes the card of this kind needs */
GAME_FN(0x5aee70, CDECLCALL, uint32_t, Cpu_HasTributesFor, (uint32_t player, uint32_t kind, int32_t allow_any))
{
    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    int32_t tributes;
    int32_t spot;
    int32_t paid;
    if (level > 6) {
        tributes = 2;
    } else if (level <= 4) {
        tributes = 0;
    } else {
        tributes = 1;
    }
    spot = -1;
    paid = 0;
    if (tributes > 0) {
        do {
            spot = (int32_t)CALL(Cpu_PickTributeFor, player, (uint32_t)spot, kind & 0xffff, (uint32_t)(allow_any == 0));
            if (spot == -1) {
                return 0;
            }
            paid++;
        } while (paid < tributes);
    }
    return 1;
}
