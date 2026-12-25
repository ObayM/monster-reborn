#include "../decomp.h"

/* 1 when a card was discarded or none fits. Flags: 1 monsters, 4 no spells, 8 spells only, 0x10 as a cost */
GAME_FN(0x5a8e10, CDECLCALL, uint32_t, Discard_PickCard, (uint32_t flags)) {
    uint32_t side = GAME_VAR(uint32_t, Duel_Seats) & 1;
    uint32_t f2 = flags & 2;
    uint32_t f4 = flags & 4;
    uint32_t f10 = flags & 0x10;
    uint32_t f8 = flags & 8;
    uint32_t f1 = flags & 1;
    uint32_t base = side * 0x351;

    if (GAME_VAR(uint8_t, Player_HandCount + base * 4) == 0)
        return 1;

    int32_t i = 0;
    uint32_t p = Player_Hand + base * 4;
    if ((uint16_t)GAME_VAR(uint8_t, Player_HandCount + base * 4) == 0)
        return 1;
    do {
        uint32_t v = GAME_VAR(uint16_t, p) & 0xfff;
        if (v != 0
            && (f1 == 0 || CALL(Card_IsMonster, v) != 0)
            && (f8 == 0 || (uint16_t)CALL(Card_Type, v) == 0x16)
            && (f4 == 0 || (uint16_t)CALL(Card_Type, v) != 0x16)
            && CALL(Hand_IsParasite, side, p) == 0) {
            if (CALL(Pick_ClickedOn, 1) == 0)
                return 0;
            int ok = 1;
            uint32_t idx = GAME_VAR(uint32_t, Cursor_Index);
            uint32_t addr = Player_Hand + (idx + base) * 4;
            uint32_t w = GAME_VAR(uint16_t, addr) & 0xfff;
            if (f1 != 0 && CALL(Card_IsMonster, w) == 0)
                ok = 0;
            if (f8 != 0 && (uint16_t)CALL(Card_Type, w) != 0x16)
                ok = 0;
            if (f4 != 0 && (uint16_t)CALL(Card_Type, w) == 0x16)
                ok = 0;
            if (CALL(Hand_IsParasite, side, addr) == 0 && ok && CALL(Pick_IsConfirmed) != 0) {
                if (f10 != 0) {
                    CALL(Hand_Use, side, GAME_VAR(uint32_t, Cursor_Index));
                    return 1;
                }
                CALL(Hand_Discard, side, GAME_VAR(uint32_t, Cursor_Index), f2);
                return 1;
            }
            return 0;
        }
        p += 4;
        i++;
    } while (i < (int32_t)(uint32_t)GAME_VAR(uint8_t, Player_HandCount + base * 4));
    return 1;
}
