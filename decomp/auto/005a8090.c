#include "../cards.h"

/* the start of a turn, one step at a time: what the cards on the table cost or do then. 1 when it's over */
#define UPKEEP GAME_VAR(uint16_t, 0xa577fe)   /* the step in the upper half */
#define GO_TO(step) (UPKEEP = (UPKEEP & 0xff) | (step) << 8)
#define NEXT_CARD() ENDING_STEP(ENDING + 1)
#define LIFE(player) COUNT(player, 0)
#define SIDE_BIT(side) ((side) ? 0x8000 : 0)
GAME_FN(0x5a8090, CDECLCALL, uint32_t, Upkeep_5a8090, (void))
{
    char text[0x80], line[0x100];
    uint32_t player = TURN_OF, flags = GAME_VAR(uint32_t, 0xa56430 + player * SIDE), skip = flags & 0x800004, id, kind, i, cost;
    switch (UPKEEP >> 8) {
    case 0:
        if (skip) { GO_TO(0xc8); return 0; }
        CALL_CDECL(0x5b9170, SIDE_BIT(player) | 0x51, 0, 0, 0);
        GAME_VAR(uint16_t, 0xa57800) &= 0x8000;
        UPKEEP += 0x100;
        return 0;
    case 1:
        while (GAME_VAR(uint8_t, 0xa57800) < 0x1b) {
            if (!CALL_CDECL(GAME_VAR(uint32_t, 0x5dd038 + GAME_VAR(uint8_t, 0xa57800) * 4), player)) return 0;
            GAME_VAR(uint16_t, 0xa57800) &= 0x80ff;
            GAME_VAR(uint8_t, 0xa57800)++;
        }
        GO_TO(0x64);
        return 0;
    case 0x64:
        GAME_VAR(uint16_t, 0xa57800) &= 0x80ff;
        UPKEEP += 0x100;
    case 0x65:
        for (; ENDING < 10; NEXT_CARD()) {
            i = ENDING;
            uint8_t *card = PLACE(player, i);
            if (!ID(card) || !(card[6] & 2)) continue;
            id = ID(card);
            switch (KIND(id)) {
            case 0x44b: case 0x46b: case 0x482: case 0x58c: case 0x590:
                kind = CALL_CDECL(0x4022e0, id);
                if (LIFE(player) > (int)CALL_CDECL(0x5a8040, kind)) { GO_TO(0x6e); return 0; }
                break;
            case 0x47a: case 0x597:
                if ((int)CALL_CDECL(0x56a290, player, i << 8 | player) > 0) { GO_TO(0x78); return 0; }
                break;
            default: continue;
            }
            CALL_CDECL(0x577840, player, i, 0, id);
        }
        GO_TO(0xc8);
        return 0;
    case 0x6e:
        id = ID(PLACE(player, ENDING));
        if (COMPUTER(player)) {
            ANSWER = 1;
            kind = KIND(id);
            if (kind == 0x44b) ANSWER = LIFE(player) > 6000;
            else if (kind == 0x482) ANSWER = (int)CALL_CDECL(0x5afe90, player) <= 0;
        } else {
            CALL_CDECL(0x5bdf40, text, 0xe8, CALL_CDECL(0x402290, id));
            cost = CALL_CDECL(0x5a8040, CALL_CDECL(0x4022e0, id));
            CALL_CDECL(0x5bdfc0, line, text, cost);
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        CALL_CDECL(0x578390, player, id, ENDING);
        UPKEEP += 0x100;
        return 0;
    case 0x6f:
        i = ENDING;
        id = ID(PLACE(player, i));
        if (ANSWER) CALL_CDECL(0x578460, player, CALL_CDECL(0x5a8040, CALL_CDECL(0x4022e0, id)));
        else CALL_CDECL(0x577840, player, i, 0, id);
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    case 0x78:
        if (COMPUTER(player)) ANSWER = 0;
        else {
            id = ID(PLACE(player, ENDING));
            CALL_CDECL(0x5bdf40, line, 0xe9, CALL_CDECL(0x402290, id));
            SHOW(line);
            YES_OR_NO(1, 0);
        }
        UPKEEP += 0x100;
        return 0;
    case 0x79:
        if (ANSWER) { UPKEEP += 0x100; return 0; }
        i = ENDING;
        CALL_CDECL(0x577840, player, i, 0, ID(PLACE(player, i)));
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    case 0x7a: {
        if (CANCELLED) { GO_TO(0x78); return 0; }
        if (!CALL_CDECL(0x5aa440, 0xf000f0)) return 0;
        uint32_t side = GAME_VAR(uint32_t, 0xa55044), place = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        if (!CALL_CDECL(0x56a140, player, side, place) || side == player && place == ENDING || !CALL_CDECL(0x5aa480)) return 0;
        CALL_CDECL(0x577b30, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c));
        NEXT_CARD();
        GO_TO(0x65);
        return 0;
    }
    case 0xc8:
        for (i = 0; i < 5; i++) {
            uint8_t *card = PLACE(player, i);
            if (ID(card) && card[6] & 2 && KIND(ID(card)) == 0x52) CALL_CDECL(0x59c8d0, player, i);
        }
        CALL_CDECL(0x59ca20, player);
        for (i = 5; i < 10; i++) {
            uint8_t *card = PLACE(player, i);
            if (!ID(card) || !(card[6] & 2)) continue;
            kind = KIND(ID(card));
            if (kind == 0x416 || kind == 0x424) CALL_CDECL(0x5b9170, SIDE_BIT(player) | 0x8b, i, 1, 0);
        }
        for (i = 5; i < 10; i++) {
            uint32_t other = 1 - player;
            uint8_t *card = PLACE(other, i);
            if (!ID(card) || !(card[6] & 2) || KIND(ID(card)) != 0x2df) continue;
            uint16_t on = CALL_CDECL(0x56fb40, other, i);
            if (on == 0xffff) continue;
            uint32_t slot = CALL_CDECL(0x56dc10, on & 0xff, on >> 8, other, i);
            if ((FIELD(uint8_t, PLACE(on, on >> 8), 0x4c + slot * 2) & 0xf) == 1) CALL_CDECL(0x5b9170, SIDE_BIT(other) | 0x8b, i, 1, 0);
        }
        CALL_CDECL(0x579930, player, 2, 0);
        UPKEEP += 0x100;
        return 0;
    }
    return 1;
}
