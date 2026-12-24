#include "../cards.h"

/* does what the player picked in the table's menu */
#define PICKED GAME_VAR(uint16_t, 0xa57802)   /* the card */
#define MENU GAME_VAR(uint16_t, 0xa57804)
#define MENU_STEP GAME_VAR(uint16_t, 0xa57808)
#define WHERE GAME_VAR(uint16_t, 0xa5780a)    /* the player in bit 8, the place above it */
#define INDEX GAME_VAR(uint8_t, 0xa5780c)
#define PICKED_SERIAL GAME_VAR(uint8_t, 0xa5780e)
GAME_FN(0x5b8c60, CDECLCALL, void, DoPicked_5b8c60, (void))
{
    uint32_t player = WHERE >> 8 & 1, place = WHERE >> 9, at, open, theirs, move;
    switch (MENU >> 3 & 0xf) {
    case 5: case 6:
        if (WHERE & 0xfe00) break;
        CALL_CDECL(0x59ff00, MENU >> 3 & 0xf);
        return;
    case 1:
        if (WHERE & 0xfe00) break;
        CALL_CDECL(0x59fd30);
        return;
    case 4:
        if (place != 0xb) break;
        if (TYPE(PICKED) < 0x15) CALL_CDECL(0x59df40, 0, 0, 1); else CALL_CDECL(0x59fd60, 0, 0, 0);
        return;
    case 0: CALL_CDECL(0x59df40, 1, 0, 1); return;
    case 10: CALL_CDECL(0x59df40, 1, 1, 0); return;
    case 11: CALL_CDECL(0x59df40, 0, 1, 0); return;
    case 3:
        switch (place) {
        case 11:
            if (TYPE(PICKED) < 0x15) switch (KIND(PICKED)) {
                case 0x47: CALL_CDECL(0x579930, WHERE >> 8 & 1, 0x11, 1); break;
                case 0x1a8:
                    GAME_VAR(uint8_t, 0xa55c95) |= 0x80;
                    CALL_CDECL(0x59d040, WHERE >> 8 & 1);
                    CALL_CDECL(0x575a10, WHERE >> 8 & 1, INDEX, player);
                    CALL_CDECL(0x5ba860, (WHERE & 0xff00) << 23 | PICKED | 0x4e0000, PICKED_SERIAL, player, INDEX, player);
                default: goto done;
            }
            CALL_CDECL(0x59fd60, 1, 0, 0);
            return;
        case 5: case 10:
            at = INDEX + place;
            open = 1;
            if (!(PLACE(player, at)[6] & 2)) { open = 0; CALL_CDECL(0x5b9170, (player ? 0x8000 : 0) | 0x91, at, 0, 0); }
            theirs = player != TURN_OF;
            move = (((theirs | player << 7) << 3 | open) << 5 | (at & 0x1f)) << 16 | PICKED;
            CALL_CDECL(0x5ba860, move, PICKED_SERIAL);
            break;
        case 0:
            theirs = (WHERE >> 8 ^ GAME_VAR(uint8_t, 0xa577fa)) & 1;
            CALL_CDECL(0x5ba860, ((WHERE & 0xff00) | theirs << 1) << 23 | (INDEX & 0x1f) << 16 | PICKED | 0x200000, PICKED_SERIAL);
            break;
        case 13: case 14: CALL_CDECL(0x59ff50, 0, player, place); break;
        }
        break;
    case 2:
        GAME_VAR(uint16_t, 0xa57840) = (GAME_VAR(uint16_t, 0xa57840) & 0xf8ff) | (INDEX & 7) << 8;
        GAME_VAR(uint16_t, 0xa577fc) = (GAME_VAR(uint16_t, 0xa577fc) & 0xff02) | 2;
        break;
    case 7: GAME_VAR(uint8_t, 0xa577ff)++; break;
    case 8:
        switch (MENU_STEP >> 8) {
        case 0:
            SHOW(6);
            CALL_CDECL(0x5bf9a0, 1, 0, 6);
            MENU_STEP += 0x100;
            return;
        case 1:
            if (ANSWER) CALL_CDECL(0x5b9170, (WHERE & 0xff00) << 7 | 0x40, 1, 0, 0);
            break;
        default: return;
        }
        break;
    case 12:
        CALL_CDECL(0x41cea0, player, place);
        player = WHERE >> 8 & 1, place = WHERE >> 9;
        CALL_CDECL(0x40c940, player, place - 11, -1, place, player, place);
        CALL_CDECL(0x44ef40, 1, player, place - 11, -1, place, player, place);
        break;
    }
done:
    MENU &= ~2;
    MENU_STEP &= 0xff;
}
