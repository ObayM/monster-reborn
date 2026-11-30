#include "../decomp.h"

/* returns 1 if the card id (low 16 bits) is in a fixed set of special cards, else 0 */
GAME_FN(0x568030, CDECLCALL, uint32_t, Card_IsSpecialId_568030, (uint32_t idx)) {
    uint32_t id = CALL_CDECL(0x4022e0, idx) & 0xffff;
    switch (id) {
    case 0xf: case 0x51: case 0x58: case 0x105:
    case 0x172: case 0x173: case 0x174:
    case 0x186: case 0x191: case 0x1a0: case 0x1a3:
    case 0x1ac: case 0x1f9: case 0x1ff: case 0x243:
    case 0x28b: case 0x2da: case 0x2e6:
    case 0x34d: case 0x3f9: case 0x458: case 0x489:
    case 0x52c: case 0x536:
    case 0x594: case 0x596: case 0x598: case 0x599:
    case 0x59f:
    case 0x5a2: case 0x5a4: case 0x5e6: case 0x5e9:
    case 0x5f5: case 0x5fc: case 0x60b:
        return 1;
    default:
        return 0;
    }
}
