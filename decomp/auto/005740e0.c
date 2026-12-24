#include "../cards.h"

/* gets the cards on the table ready for a new turn: some monsters and most spells and traps get a flag */
GAME_FN(0x5740e0, CDECLCALL, uint32_t, Command_5740e0, (void))
{
    uint32_t player = PLAYER, busy = CALL_CDECL(0x481210);
    if (busy) return busy;
    for (uint32_t side = 0; side < 2; side++)
        for (uint32_t i = 0; i < 5; i++) {
            uint8_t *card = PLACE(side, i);
            if (!(card[6] & 2)) continue;
            switch ((uint16_t)CALL_CDECL(0x4022e0, ID(card))) {
            case 0xf: case 0x1ac: case 0x243: case 0x2da: case 0x2e6: case 0x458: case 0x536: case 0x540: case 0x5e9: card[7] |= 2;
            }
        }
    for (uint32_t side = 0; side < 2; side++) {
        uint32_t any = CALL_CDECL(0x5699c0, 0x49c);
        for (uint32_t i = 5; i < 11; i++) {
            uint8_t *card = PLACE(side, i);
            if (!ID(card) || card[6] & 2) continue;
            uint16_t kind = CALL_CDECL(0x4025d0, ID(card));
            if (kind == 0x15 || kind == 0x16 && (side == player || !any)) card[7] |= 4;
        }
    }
    return END_COMMAND();
}
