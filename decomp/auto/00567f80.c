#include "../cards.h"

/* spells that change one player's life, hand or deck */
GAME_FN(0x567f80, CDECLCALL, uint32_t, Card_TargetsPlayer, (uint32_t id))
{
    switch (KIND(id)) {
    case 0x151 ... 0x159: case 0x3c8: case 0x3ca: case 0x3ee: case 0x3ef: case 0x3f2: case 0x3f6: case 0x401: case 0x40f: case 0x42e: case 0x42f: case 0x435:
        return 1;
    }
    return 0;
}
