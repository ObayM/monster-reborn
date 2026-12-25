#include "../cards.h"

/* does what the player picked in the table's menu */
#define PICKED GAME_VAR(uint16_t, Menu_Card)   /* the card */
#define MENU GAME_VAR(uint16_t, Menu_State)
#define MENU_STEP GAME_VAR(uint16_t, Menu_Cursor)
#define WHERE GAME_VAR(uint16_t, Menu_Place)    /* the player in bit 8, the place above it */
#define INDEX GAME_VAR(uint8_t, Menu_Index)
#define PICKED_SERIAL GAME_VAR(uint8_t, Menu_Serial)
GAME_FN(0x5b8c60, CDECLCALL, void, Menu_DoPicked, (void))
{
    uint32_t player = WHERE >> 8 & 1, place = WHERE >> 9, at, open, theirs, move;
    switch (MENU >> 3 & 0xf) {
    case 5: case 6:
        if (WHERE & 0xfe00) break;
        CALL(Menu_DoSwitchPosition, MENU >> 3 & 0xf);
        return;
    case 1:
        if (WHERE & 0xfe00) break;
        CALL_CDECL(AT_Menu_DoFlipSummon);
        return;
    case 4:
        if (place != 0xb) break;
        if (TYPE(PICKED) < 0x15) CALL(Menu_StepSummon, 0, 0, 1); else CALL(Menu_DoActivate, 0, 0, 0);
        return;
    case 0: CALL(Menu_StepSummon, 1, 0, 1); return;
    case 10: CALL(Menu_StepSummon, 1, 1, 0); return;
    case 11: CALL(Menu_StepSummon, 0, 1, 0); return;
    case 3:
        switch (place) {
        case 11:
            if (TYPE(PICKED) < 0x15) switch (KIND(PICKED)) {
                case 0x47: CALL(Player_ChangeFlag, WHERE >> 8 & 1, 0x11, 1); break;
                case 0x1a8:
                    GAME_VAR(uint8_t, 0xa55c95) |= 0x80;
                    CALL(Player_PayChainEnergy, WHERE >> 8 & 1);
                    CALL(Hand_Use, WHERE >> 8 & 1, INDEX, player);
                    CALL(Effect_QueueAlways, (WHERE & 0xff00) << 23 | PICKED | 0x4e0000, PICKED_SERIAL, player, INDEX, player);
                default: goto done;
            }
            CALL(Menu_DoActivate, 1, 0, 0);
            return;
        case 5: case 10:
            at = INDEX + place;
            open = 1;
            if (!(PLACE(player, at)[6] & 2)) { open = 0; CALL(Event_Post, (player ? 0x8000 : 0) | 0x91, at, 0, 0); }
            theirs = player != TURN_OF;
            move = (((theirs | player << 7) << 3 | open) << 5 | (at & 0x1f)) << 16 | PICKED;
            CALL(Effect_QueueAlways, move, PICKED_SERIAL);
            break;
        case 0:
            theirs = (WHERE >> 8 ^ GAME_VAR(uint8_t, Duel_Phase)) & 1;
            CALL(Effect_QueueAlways, ((WHERE & 0xff00) | theirs << 1) << 23 | (INDEX & 0x1f) << 16 | PICKED | 0x200000, PICKED_SERIAL);
            break;
        case 13: case 14: CALL(Menu_DoSearchCard, 0, player, place); break;
        }
        break;
    case 2:
        GAME_VAR(uint16_t, Battle_State) = (GAME_VAR(uint16_t, Battle_State) & 0xf8ff) | (INDEX & 7) << 8;
        GAME_VAR(uint16_t, Duel_PhaseStep) = (GAME_VAR(uint16_t, Duel_PhaseStep) & 0xff02) | 2;
        break;
    case 7: GAME_VAR(uint8_t, 0xa577ff)++; break;
    case 8:
        switch (MENU_STEP >> 8) {
        case 0:
            SHOW(6);
            CALL(Dialog_SetKind, 1, 0, 6);
            MENU_STEP += 0x100;
            return;
        case 1:
            if (ANSWER) CALL(Event_Post, (WHERE & 0xff00) << 7 | 0x40, 1, 0, 0);
            break;
        default: return;
        }
        break;
    case 12:
        CALL(sub_41cea0, player, place);
        player = WHERE >> 8 & 1, place = WHERE >> 9;
        CALL(Selection_Open, player, place - 11, -1, place, player, place);
        CALL(Sound_PlayMenu, 1, player, place - 11, -1, place, player, place);
        break;
    }
done:
    MENU &= ~2;
    MENU_STEP &= 0xff;
}
