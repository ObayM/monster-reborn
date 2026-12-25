#include "../cards.h"

/* cards that do something when they go to the graveyard */
GAME_FN(0x5ae8f0, CDECLCALL, uint32_t, Cpu_IsWorthLosing, (uint32_t card)) {
    switch (KIND(card)) {
    case KIND_SANGAN: case 0x12f: case 0x136: case 0x138: case 0x139: case 0x140: case 0x1cd:
    case 0x1de: case KIND_WITCH_OF_THE_BLACK_FOREST: case 0x412: case 0x414: case 0x454: case 0x456:
    case 0x45a ... 0x45d: case 0x45f: case 0x460: case 0x463: case 0x4da: case 0x4e9: case 0x57d:
        return 1;
    }
    return 0;
}
