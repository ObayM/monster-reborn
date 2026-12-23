#include "../decomp.h"

/* adds card-ID-specific and card-field-specific deltas to two outcome accumulators */
GAME_FN(0x56fd40, CDECLCALL, uint32_t, CardAdjustOutcome_56fd40,
        (uint8_t *card, uint32_t cardIndex, uint32_t *outA, uint32_t *outB))
{
    uint32_t d1 = 0;
    uint32_t d2 = 0;
    uint32_t id = CALL_CDECL(0x4022e0, cardIndex) & 0xffffu;

    switch (id) {
    case 0x12c:
        if (card[2] == 0x0f) { d1 = 300; d2 = 300; }
        break;
    case 0x12d:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x200) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x12e:
        if (card[2] == 0x03) { d1 = 300; d2 = 300; }
        break;
    case 0x12f:
        d1 = 1000;
        break;
    case 0x130:
        if (card[2] == 0x0a) { d1 = 300; d2 = 300; }
        break;
    case 0x131:
        if (card[2] == 0x0a) d1 = 700;
        break;
    case 0x132:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x100) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x133:
        if (card[2] == 0x0b) { d1 = 300; d2 = 300; }
        break;
    case 0x134:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x300) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x135:
        if (card[2] == 0x0d) { d1 = 300; d2 = 300; }
        break;
    case 0x136:
        d1 = 500;
        break;
    case 0x137:
        if (card[2] == 0x11) { d1 = 300; d2 = 300; }
        break;
    case 0x138:
        d2 = 800;
        break;
    case 0x139:
        d1 = 700;
        d2 = d1;
        break;
    case 0x13a:
        if (card[2] == 0x01) { d1 = 300; d2 = 300; }
        break;
    case 0x13b:
        if (card[2] == 0x13) { d1 = 300; d2 = 300; }
        break;
    case 0x13c:
        if ((CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)card) & 0xffffu) == 0x3d) {
            d1 = 500;
        } else if ((CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)card) & 0xffffu) == 0x3e) {
            d1 = 500;
        } else if ((CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)card) & 0xffffu) == 0x4e1) {
            d1 = 500;
        }
        break;
    case 0x13e:
        if (card[2] == 0x0c) { d1 = 300; d2 = 300; }
        break;
    case 0x140:
        d1 = 700;
        break;
    case 0x141:
        if (card[2] == 0x02) { d1 = 300; d2 = 300; }
        break;
    case 0x142:
        if (card[2] == 0x12) { d1 = 300; d2 = 300; }
        break;
    case 0x143:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x500) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x144:
        if (card[2] == 0x07) { d1 = 300; d2 = 300; }
        break;
    case 0x145:
        if (card[2] == 0x09) { d1 = 300; d2 = 300; }
        break;
    case 0x146:
        if (card[2] == 0x10) { d1 = 300; d2 = 300; }
        break;
    case 0x147:
        if (card[2] == 0x0e) { d1 = 300; d2 = 300; }
        break;

    case 0x28a:
        d1 = 500;
        break;
    case 0x28d:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x400) d1 = 700;
        break;
    case 0x291:
        d1 = 300;
        d2 = 300;
        break;
    case 0x29b:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x100) d1 = 700;
        break;
    case 0x3f4:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x400) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x3f5:
        if ((*(uint16_t *)(card + 2) & 0xff00) == 0x600) { d1 = 400; d2 = (uint32_t)-200; }
        break;
    case 0x412:
        d1 = 500;
        d2 = 500;
        break;
    case 0x422:
        d1 = (uint32_t)-500;
        d2 = d1;
        break;
    case 0x49e:
        if (card[2] == 0x0f) d1 = 700;
        break;
    case 0x4da:
        d1 = (uint32_t)-500;
        break;
    case 0x58c:
        d1 = 1000;
        d2 = (uint32_t)-1000;
        break;
    case 0x58e:
        if (card[2] == 0x0f) d1 = 800;
        break;
    case 0x604:
        if ((CALL_CDECL(0x4022e0, (uint32_t)*(uint16_t *)card) & 0xffffu) == 0x53b) d1 = 300;
        break;
    default:
        break;
    }

    *outA = *outA + d1;
    *outB = *outB + d2;
    return (uint32_t)outB;
}
