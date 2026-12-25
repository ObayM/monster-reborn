#include "../decomp.h"

/* builds the 20-byte message sent via Effect_CanUseFaceUp */
static void BuildMsg_5a08f0(uint8_t *buf, uint32_t p1, uint32_t side, int32_t p3, uint32_t v, int first) {
    uint32_t i;
    uint16_t f12;
    for (i = 0; i < 20; i++) buf[i] = 0;
    f12 = (uint16_t)((((uint32_t)(p3 + 5) << 1) & 0x3e) ^ ((side & 1) | (first ? 0x4000 : 0)));
    f12 |= 0x1000;
    FIELD(uint16_t, buf, 0) = (uint16_t)p1;
    FIELD(uint16_t, buf, 2) = f12;
    FIELD(uint16_t, buf, 4) = (uint16_t)((((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) << 5);
}

GAME_FN(0x5a08f0, CDECLCALL, uint16_t, Spell_GetActions, (uint32_t p1, uint32_t side, int32_t p3)) {
    uint32_t result = 0;
    uint8_t *ent = (uint8_t *)(SpellPlace_Card + (uint32_t)p3 * 0x90 + (side & 1) * 0xd44);
    uint32_t v = *(uint32_t *)ent;
    uint8_t buf[20];
    uint32_t r;

    if (GAME_VAR(int32_t, Cursor_Place) <= 10) {
        r = CALL(Card_IsProhibited, p1 & 0xffff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2);
        if (r != 0) {
            if (side == (GAME_VAR(uint32_t, Duel_Seats) & 1)) {
                CALL(Hint_Set, 0x10);
            }
            return 0;
        }
    }

    if (side == ((uint32_t)(uint8_t)~GAME_VAR(uint8_t, Duel_Seats) & 1)) {
        if (CALL(Card_IsMonster, p1) == 0 && (ent[6] & 2) != 0 &&
            CALL(Card_IsInSet, p1 & 0xffff) != 0) {
            BuildMsg_5a08f0(buf, p1, side, p3, *(uint32_t *)ent, 1);
            CALL(Hint_Set, 4);
            if (CALL(Effect_CanUseFaceUp, buf, 0) != 0) return 8;
            return 0;
        }
        return 0;
    }

    r = CALL(Card_Type, p1) & 0xffff;
    if (r == 0x15) {
        if ((ent[6] & 2) == 0) {
            CALL(Hint_Set, 4);
            if ((ent[7] & 4) == 0) {
                CALL(Hint_Set, 1);
                goto end;
            }
            goto send_ed20;
        }
        if (CALL(Card_IsMonster, p1) != 0) goto end;
        if (CALL(Card_HasFieldEffect, p1 & 0xffff) == 0) goto end;
        BuildMsg_5a08f0(buf, p1, side, p3, *(uint32_t *)ent, 0);
        CALL(Hint_Set, 4);
        if (CALL(Effect_CanUseFaceUp, buf, 0) != 0) result = 8;
    } else if (r == 0x16) {
        uint32_t esi;
        uint16_t cx, ax;
        if ((ent[6] & 2) != 0) {
            if (CALL(Card_IsMonster, p1) != 0) goto end;
            if (CALL(Card_HasFieldEffect, p1 & 0xffff) == 0) goto end;
            CALL(Hint_Set, 4);
            if (CALL(Place_CanUseFaceUp, side, (uint32_t)(p3 + 5), p1 & 0xffff) != 0) result = 8;
            goto end;
        }
        CALL(Hint_Set, 4);
        if ((ent[7] & 4) == 0) goto end;
        esi = ((CALL(Card_SpellIcon, p1) & 0xffff) == 5) ? 1 : 0;
        cx = GAME_VAR(uint16_t, Duel_Phase);
        ax = cx & 0xe;
        if ((ax == 4 || ax == 8) && (((uint8_t)cx ^ GAME_VAR(uint8_t, Duel_Seats)) & 1) == 0) {
            esi = 1;
        }
        if (ax == 2) {
            if ((CALL(Card_Kind, p1) & 0xffff) != 0x428) {
                cx = GAME_VAR(uint16_t, Duel_Phase);
                goto check_esi;
            }
            goto do_send;
        }
    check_esi:
        if (esi == 0) {
            if ((cx & 0xe) == 6) {
                CALL(Hint_Set, 5);
            }
            goto end;
        }
    do_send:
        if ((CALL(Card_SpellIcon, p1) & 0xffff) == 3) {
            CALL(Hint_Set, 10);
        }
    send_ed20:
        if (CALL(Place_CanUseSet, side, (uint32_t)(p3 + 5), p1 & 0xffff) != 0) result = 8;
    } else {
        goto end;
    }

end:
    if (CALL(Card_IsMonster, p1) == 0 && CALL(Place_HasMark, side, 0xb, 0x520) != 0) {
        result &= 0xfff7;
    }
    return result & 0xffff;
}
