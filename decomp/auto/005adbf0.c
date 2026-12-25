#include "../types/summon.h"

/* Special summon of a monster that brings itself out of the hand by its own effect */
GAME_FN(0x5adbf0, CDECLCALL, void, Summon_Itself,
        (uint32_t player, uint32_t hand_index, uint32_t place, uint32_t tributes, uint32_t defense)) {
    if ((int32_t)place < 0)
        return;

    uint32_t target = (SUMMON.target & 0xffff4000) ^ (player & 1);
    target |= (place & 0x1f) << 1 | (hand_index & 0xff) << 6 | 0x4000 | (defense == 0) << 15;

    /* the tributes, one byte each: its place, bit 4 whose monster it is, bit 7 that it is given */
    if (tributes == 0) {
        SUMMON.target = target & 0xf1ffffff;
    } else {
        uint32_t second = (tributes >> 8) & 0xff;
        uint32_t third = (tributes >> 16) & 0xff;
        uint32_t packed = (third & 0x10) << 2 | (second & 0x10) << 1 | (tributes & 0x10);
        packed = packed << 2 | (third & 7);
        packed = packed << 2 | (third & 0x80);
        packed = packed << 1 | (second & 0x87);
        packed = packed << 1 | (tributes & 0x80);
        packed = packed << 2 | (tributes & 7);
        SUMMON.target = packed << 16 | (target & 0x8000ffff);
    }

    Card *card = &PLAYER_OF(player)->hand[hand_index];
    GAME_VAR(uint32_t, ADDR(Summon_Card)) = (GAME_VAR(uint32_t, ADDR(Summon_Card)) & 0xffff0000) | (card->word & 0xfff);
    CALL(Card_Copy, &SUMMON.copy, card);

    uint16_t state = SUMMON.state;
    SUMMON.how = HOW_PROPERLY | HOW_SPECIAL;
    SUMMON.state = (state & 0xfffb) | SUMMON_ITSELF << 2;

    CALL(Player_PayChainEnergy, player);
    CALL(Summon_Start);
}
