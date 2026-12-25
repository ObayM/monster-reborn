#include "../decomp.h"

GAME_FN(0x5bc050, CDECLCALL, uint32_t, Duel_CheckWin, (void)) {
    uint32_t a = GAME_VAR(uint32_t, Duel_Seats);
    uint8_t cl = GAME_VAR(uint8_t, Duel_Phase);
    uint16_t w;
    uint32_t i, n, r;

    if ((cl & 0x10) && !((((uint8_t)~(uint8_t)a) ^ cl) & 1)) {
        return 0;
    }
#define PF(k) (*(uint16_t *)(Player_BanishedCount + (uint32_t)(k) * 0xd44))
#define QV(k) (*(uint16_t *)(Player_LifePoints + (uint32_t)(k) * 0xd44))
    if ((GAME_VAR(uint32_t, Player_BanishedCount) & 0x100) || (GAME_VAR(uint32_t, 0xa56ab0) & 0x100)) {
        i = a & 1;
        w = GAME_VAR(uint16_t, Duel_Phase);
        w |= 0xc0;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        if (!(PF(i) & 0x100)) {
            w = (w & 0xff7f) | 0x40;
            GAME_VAR(uint16_t, Duel_Phase) = w;
        }
        n = (~a) & 1;
        if (PF(n) & 0x100) goto end;
        w = (w & 0xffbf) | 0x80;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        goto end;
    }

    r = CALL(Player_HasExodia, a & 1);
    a = GAME_VAR(uint32_t, Duel_Seats);
    i = a & 1;
    n = (~a) & 1;
    PF(i) = (uint16_t)(((r & 1) << 9) | (PF(i) & 0xfdff));
    r = CALL(Player_HasExodia, n);
    a = GAME_VAR(uint32_t, Duel_Seats);
    i = a & 1;
    n = (~a) & 1;
    PF(n) = (uint16_t)(((r & 1) << 9) | (PF(n) & 0xfdff));

    if ((GAME_VAR(uint32_t, Player_BanishedCount) & 0x200) || (GAME_VAR(uint32_t, 0xa56ab0) & 0x200)) {
        w = GAME_VAR(uint16_t, Duel_Phase);
        w |= 0xc0;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        if (!(PF(n) & 0x200)) {
            w = (w & 0xff7f) | 0x40;
            GAME_VAR(uint16_t, Duel_Phase) = w;
        }
        if (PF(i) & 0x200) goto end;
        w = (w & 0xffbf) | 0x80;
        GAME_VAR(uint8_t, Duel_Terrain) |= 0x10;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        return 1;
    }

    r = CALL(Player_HasDestinyBoard, a & 1);
    a = GAME_VAR(uint32_t, Duel_Seats);
    i = a & 1;
    n = (~a) & 1;
    PF(i) = (uint16_t)(((r & 1) << 10) | (PF(i) & 0xfbff));
    r = CALL(Player_HasDestinyBoard, n);
    a = GAME_VAR(uint32_t, Duel_Seats);
    i = a & 1;
    n = (~a) & 1;
    PF(n) = (uint16_t)(((r & 1) << 10) | (PF(n) & 0xfbff));

    if ((GAME_VAR(uint32_t, Player_BanishedCount) & 0x400) || (GAME_VAR(uint32_t, 0xa56ab0) & 0x400)) {
        w = GAME_VAR(uint16_t, Duel_Phase);
        w |= 0xc0;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        if (!(PF(n) & 0x400)) {
            w = (w & 0xff7f) | 0x40;
            GAME_VAR(uint16_t, Duel_Phase) = w;
        }
        if (PF(i) & 0x400) goto end;
        w = (w & 0xffbf) | 0x80;
        GAME_VAR(uint16_t, Duel_Phase) = w;
        goto end;
    }

    if (GAME_VAR(uint16_t, Player_LifePoints) != 0 && GAME_VAR(uint16_t, 0xa56aa8) != 0) {
        return 0;
    }
    w = GAME_VAR(uint16_t, Duel_Phase);
    w |= 0xc0;
    GAME_VAR(uint16_t, Duel_Phase) = w;
    if (QV(i) > QV(n)) {
        w = (w & 0xff7f) | 0x40;
        GAME_VAR(uint16_t, Duel_Phase) = w;
    }
    if (QV(i) >= QV(n)) goto end;
    w = (w & 0xffbf) | 0x80;
    GAME_VAR(uint8_t, Duel_Terrain) |= 0x10;
    GAME_VAR(uint16_t, Duel_Phase) = w;
    return 1;
end:
    GAME_VAR(uint8_t, Duel_Terrain) |= 0x10;
    return 1;
#undef PF
#undef QV
}
