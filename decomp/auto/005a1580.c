#include "../decomp.h"

#define DS_S32 GAME_VAR(uint32_t, 0xa57840)
#define DS_S16 GAME_VAR(uint16_t, 0xa57840)
#define DS_SB1 GAME_VAR(uint8_t, 0xa57841)
#define DS_R32 GAME_VAR(uint32_t, 0xa577fc)
#define DS_R16 GAME_VAR(uint16_t, 0xa577fc)

static uint32_t sub_5a1580_flag(uint32_t v) { return v ? 0x8000u : 0u; }
static void sub_5a1580_setR(uint32_t mask, uint32_t v) { DS_R16 = (uint16_t)((DS_R32 & mask) | v); }
static void sub_5a1580_setFB(void) {
    uint32_t a = GAME_VAR(uint8_t, 0xa577fa);
    GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)(a | 0x100);
}
static void sub_5a1580_inc(void) {
    uint32_t r = DS_R32;
    DS_R16 ^= (uint16_t)(uint8_t)(((uint8_t)(r + 1)) ^ (uint8_t)r);
}

/* per-player state machine step; state byte at 0xa577fc selects the case */
GAME_FN(0x5a1580, CDECLCALL, uint32_t, sub_5a1580, (uint32_t p)) {
    uint32_t t = ((p + 1) << 15) - (p + 1);
    t <<= 1;
    t ^= (uint8_t)DS_S32;
    t &= 2;
    DS_S16 ^= (uint16_t)t;

    switch (DS_R32 & 0xff) {
    case 0: {
        uint32_t edi;
        if (CALL(Monster_CanHitPlayer, p, (DS_S32 >> 8) & 7) != 0) goto set4;
        if (CALL(Monster_IgnoresSpells, p, (DS_S32 >> 8) & 7) == 0) {
            edi = 1 - p;
            if ((int32_t)CALL(Field_CountAffected, edi, 0x422) > 0) {
                uint32_t b;
                CALL(Event_Post_5b9170, sub_5a1580_flag(edi) | 0x1e, 0x422, 0, 0);
                if (CALL(Field_CountAffected, edi, 0x422) != 1) goto set2;
                b = 0;
                do {
                    if (CALL(Place_CountAffecting, edi, b, 0x422) != 0) break;
                    b++;
                } while ((int32_t)b < 5);
                {
                    uint32_t v = ((b & 7) << 11) | (DS_S32 & 0xc7ff);
                    uint32_t r = DS_R32;
                    DS_S16 = (uint16_t)v;
                    DS_R16 = (uint16_t)((r & 0xff04) | 4);
                }
                return 0;
            }
        }
        if (CALL(Monster_AttacksDirectly, p, (DS_S32 >> 8) & 7) == 0) goto set2;
        {
            uint32_t v = GAME_VAR(uint8_t, Duel_Seats);
            v = (v >> 1) & 3;
            if (((v >> (p & 31)) & 1) != 0) goto set4;
        }
        CALL(sub_5bf800, 0xdf);
        CALL(SetGlobalPair_5bf9a0, 1, 0);
        sub_5a1580_setR(0xff01, 1);
        return 0;
    set2:
        sub_5a1580_setR(0xff02, 2);
        return 0;
    set4:
        DS_S16 |= 4;
        sub_5a1580_setR(0xff04, 4);
        return 0;
    }
    case 1:
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            DS_S16 |= 4;
            sub_5a1580_setR(0xff04, 4);
            return 0;
        }
        sub_5a1580_inc();
        return 0;
    case 2: {
        uint32_t v = GAME_VAR(uint8_t, Duel_Seats);
        v = (v >> 1) & 3;
        if (((v >> (p & 31)) & 1) == 0) {
            CALL(sub_413b20);
            sub_5a1580_inc();
            return 0;
        }
        if (CALL(Check_SetFlagBit2, p, (DS_S32 >> 8) & 7) == 0) {
            CALL(Event_Post_5b9170, sub_5a1580_flag(p) | 0x35, DS_SB1 & 7, 1, 0);
            DS_R16 &= 0xff00;
            sub_5a1580_setFB();
            return 0;
        }
        {
            uint32_t a = GAME_VAR(uint16_t, 0xa579a6);
            uint32_t n, a2, a3, a4;
            if (a & 2) {
                DS_S16 |= 4;
                sub_5a1580_setR(0xff04, 4);
                return 0;
            }
            n = ((a & 0x380) << 4) | (DS_S32 & 0xc7ff);
            DS_S16 = (uint16_t)n;
            a4 = (((uint8_t)n >> 1) & 1) + 1;
            a3 = (DS_S32 >> 11) & 7;
            a2 = DS_SB1 & 7;
            CALL(Event_Post_5b9170, sub_5a1580_flag(p) | 0x33, a2, a3, a4);
        }
        return 1;
    }
    case 3:
        CALL(sub_5929d0);
        if (CALL(sub_5aa440, 0xf00000) == 0 ||
            CALL(Monster_CanFight, p, (DS_S32 >> 8) & 7, GAME_VAR(uint32_t, 0xa55044), GAME_VAR(uint32_t, 0xa5504c)) == 0 ||
            CALL(sub_5aa480) == 0) {
            if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102) != 0) {
                CALL(Event_Dispatch, 2);
                CALL(sub_5bdbd0, p, 0, (DS_S32 >> 8) & 7);
                DS_R16 &= 0xff00;
                sub_5a1580_setFB();
                if (((uint8_t)DS_S32 & 0x80) != 0) {
                    uint32_t s = DS_S32;
                    CALL(Event_Post_5b9170, (s << 15) | 0x35, DS_SB1 & 7, 1, 0);
                }
            }
            return 0;
        }
        {
            uint32_t e = GAME_VAR(uint8_t, 0xa5504c) & 7;
            DS_S16 = (uint16_t)((e << 11) | (DS_S32 & 0xc7ff));
        }
        sub_5a1580_inc();
        return 0;
    case 4:
        if (((uint8_t)DS_S32 & 4) != 0) {
            uint32_t c;
            CALL(Event_Post_5b9170, sub_5a1580_flag(p) | 0x34, DS_SB1 & 7, 1, 0);
            c = DS_S32 & 0xefff;
            c |= 0x2800;
            DS_S16 = (uint16_t)c;
            return 1;
        } else {
            uint32_t s = DS_S32;
            uint32_t a4 = (((uint8_t)s >> 1) & 1) + 1;
            uint32_t a3 = (s >> 11) & 7;
            uint32_t a2 = DS_SB1 & 7;
            CALL(Event_Post_5b9170, sub_5a1580_flag(p) | 0x33, a2, a3, a4);
        }
        return 1;
    default:
        return 1;
    }
}
