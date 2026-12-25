#include "../decomp.h"

GAME_FN(0x5a4c60, CDECLCALL, uint32_t, EndPhase_Graverobber, (uint32_t param)) {
    uint32_t g = GAME_VAR(uint32_t, Duel_ListState);
    if ((g & 0x7f00) >= 0x200)
        return 1;
    for (;;) {
        uint32_t key = ((g >> 8) & 0x7f) ^ param;
        if (CALL(Player_HasMark, key, 0x443) == 0) {
            uint32_t v = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t d = (((v & 0xff00u) + 0x100u) ^ v) & 0x7f00u;
            GAME_VAR(uint32_t, Duel_ListState) = (v & 0xffff0000u) | ((v ^ d) & 0xffffu);
            g = GAME_VAR(uint32_t, Duel_ListState);
            if ((g & 0x7f00) >= 0x200)
                return 1;
            continue;
        }

        uint32_t a = key & 1;
        uint32_t base = a * 0xd44u;

        int32_t cnt = (int32_t)*(uint8_t *)(Player_HandCount + base) - 1;
        if (cnt >= 0) {
            uint8_t *p = (uint8_t *)(Player_Hand + base) + (uint32_t)cnt * 4;
            do {
                uint32_t val = *(uint32_t *)p;
                uint32_t arg2 = ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2;
                if (CALL(Player_FindStolenCard, key, arg2) != 0) {
                    uint32_t id = CALL(Card_FromKind, 0x443);
                    CALL(Event_ShowCard, key, id);
                    CALL(Hand_Discard, key, (uint32_t)cnt, 0);
                }
                cnt--;
                p -= 4;
            } while (cnt >= 0);
        }

        {
            uint8_t *p = (uint8_t *)(SpellPlace_Card + base);
            int32_t idx = 5;
            do {
                uint32_t val = *(uint32_t *)p;
                if ((val & 0xfff) != 0 && (p[6] & 2) == 0) {
                    uint32_t arg2 = ((val >> 12) & 1) + ((val >> 24) & 0x7f) * 2;
                    if (CALL(Player_FindStolenCard, key, arg2) != 0) {
                        uint32_t id1 = CALL(Card_FromKind, 0x443);
                        CALL(Event_ShowCard, key, id1);
                        uint32_t id2 = CALL(Card_FromKind, 0x443) & 0xffff;
                        CALL(Place_SendToGrave, key, (uint32_t)idx, 0, id2);
                    }
                }
                idx++;
                p += 0x90;
            } while (idx <= 10);
        }

        {
            uint32_t v = GAME_VAR(uint32_t, Duel_ListState);
            uint32_t d = (((v & 0xff00u) + 0x100u) ^ v) & 0x7f00u;
            GAME_VAR(uint32_t, Duel_ListState) = (v & 0xffff0000u) | ((v ^ d) & 0xffffu);
        }
        return 0;
    }
}
