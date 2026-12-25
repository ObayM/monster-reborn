#include "../decomp.h"

GAME_FN(0x5be8e0, CDECLCALL, void, Deck_AddCard, (uint32_t param)) {
    uint16_t *tbl = &Trunk_Cards;
    uint16_t *list = &Deck_Main;
    uint32_t idx;
    uint32_t w;
    uint32_t val;
    uint32_t count;

    CALL(Trunk_BeforeAdd, param);
    if (CALL(Deck_HasRoomForCopy, param) != 0 && Deck_MainCount < 0x50) {
        idx = param & 0xffff;
        w = tbl[idx];
        val = ((((w & 0xff00) + 0x100) ^ w) & 0x300) ^ w;
        count = Deck_MainCount & 0xffff;
        tbl[idx] = (uint16_t)val;
        list[count] = (uint16_t)param;
        Deck_MainCount = (uint16_t)(Deck_MainCount + 1);
    }
}
