#include "../cards.h"

/* is the card one of a list, or of the one in 567b00 (0x28a only when its field at 10 isn't 2)? */
GAME_FN(0x567c90, CDECLCALL, uint32_t, InList_567c90, (uint8_t *card))
{
    if (CALL_CDECL(0x567b00, EFFECT_ID(card))) return KIND(EFFECT_ID(card)) != 0x28a || FIELD(uint16_t, card, 10) != 2;
    switch (KIND(EFFECT_ID(card))) {
    case 0x13f: case 0x15c: case 0x2a8: case 0x2a9: case 0x2ac: case 0x3ab: case 0x3c0: case 0x3c9: case 0x3de: case 0x3ea: case 0x3f7: case 0x3f8: case 0x3ff: case 0x403: case 0x413: case 0x430: case 0x431: case 0x433: case 0x434: case 0x43a: case 0x44a: case 0x485: case 0x49b: case 0x4bb: case 0x4be: case 0x4c4: case 0x4dc: case 0x4e0: case 0x515: case 0x524: case 0x525: case 0x527: case 0x52d: case 0x587: case 0x594: case 0x5ab: case 0x5f7: case 0x5fe: case 0x60a:
        return 1;
    }
    return 0;
}
